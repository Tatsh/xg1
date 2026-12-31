#include "n64/resource/romdmabuffered.h"

#include "common/memory.h"
#include "n64/resource/lzhufdecode.h"

void ReadRomWithDoubleBufferedDma(u32 romAddress, u32 size, void *destination) {
    ResourceStreamState stream;
    OSMesg message;
    /* The empty constraints preserve SN64 argument scheduling without emitting instructions. */
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
    register u8 *transferBuffer __asm__("$4");
#else
    u8 *transferBuffer;
#endif
    OSIoMesg *request;
    u32 address;
    u8 *output = destination;
    u32 transferSize;
    u8 *dmaBanks;

    stream.nextRomAddress = romAddress;
    stream.remainingSize = size;
    stream.bank = 0;
    stream.cursor = 0;
    stream.availableSize = 0;
    g_nPendingResourceStreamDmaTransfers = 0;
    if (size > RESOURCE_STREAM_BANK_SIZE) {
        size = RESOURCE_STREAM_BANK_SIZE;
    }
    stream.prefetchSize = size;
    if (size) {
        dmaBanks = (u8 *)g_abResourceStreamDmaBuffers;
        transferBuffer = g_abResourceStreamDmaBuffers[1];
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
        __asm__("" : : "r"(transferBuffer));
#endif
        transferSize = (size + ROM_DMA_BUFFER_ALIGNMENT - 1) & -ROM_DMA_BUFFER_ALIGNMENT;
        osInvalDCache(transferBuffer, transferSize);
        request = &g_adResourceStreamIoMessage;
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
        __asm__("" : : "r"(request));
#endif
        address = stream.nextRomAddress;
        osPiStartDma(request,
                     OS_MESG_PRI_NORMAL,
                     OS_READ,
                     address,
                     dmaBanks + (1 - stream.bank) * RESOURCE_STREAM_BANK_SIZE,
                     transferSize,
                     &g_adPiDmaCompletionQueue);
        g_nPendingResourceStreamDmaTransfers++;
        stream.nextRomAddress += stream.prefetchSize;
        stream.remainingSize -= stream.prefetchSize;
    }
    while (stream.prefetchSize) {
        s32 *pendingTransfers = &g_nPendingResourceStreamDmaTransfers;
        u32 bank;
        u32 available;

        dmaBanks = (u8 *)g_abResourceStreamDmaBuffers;
        if (*pendingTransfers) {
            osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
            (*pendingTransfers)--;
        }
        bank = stream.bank;
        available = stream.prefetchSize;
        stream.cursor = 0;
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
        __asm__("" : "=r"(bank), "=r"(available) : "0"(bank), "1"(available), "m"(stream.cursor));
#endif
        stream.bank = 1 - bank;
        stream.availableSize = available;
        transferSize = stream.remainingSize;
        if (!transferSize) {
            stream.prefetchSize = 0;
        } else {
            if (transferSize > RESOURCE_STREAM_BANK_SIZE) {
                transferSize = RESOURCE_STREAM_BANK_SIZE;
            }
            stream.prefetchSize = transferSize;
            if (transferSize) {
                transferBuffer = dmaBanks + (1 - stream.bank) * RESOURCE_STREAM_BANK_SIZE;
                transferSize += ROM_DMA_BUFFER_ALIGNMENT - 1;
                transferSize &= -ROM_DMA_BUFFER_ALIGNMENT;
                osInvalDCache(transferBuffer, transferSize);
                request = &g_adResourceStreamIoMessage;
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
                __asm__("" : : "r"(request));
#endif
                address = stream.nextRomAddress;
                osPiStartDma(request,
                             OS_MESG_PRI_NORMAL,
                             OS_READ,
                             address,
                             dmaBanks + (1 - stream.bank) * RESOURCE_STREAM_BANK_SIZE,
                             transferSize,
                             &g_adPiDmaCompletionQueue);
                g_nPendingResourceStreamDmaTransfers++;
                stream.nextRomAddress += stream.prefetchSize;
                stream.remainingSize -= stream.prefetchSize;
            }
        }
        MoveOverlappingMemory(
            output, g_abResourceStreamDmaBuffers[stream.bank], stream.availableSize);
        output += stream.availableSize;
    }
}
