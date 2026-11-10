#include "n64/romdmabuffered.h"

#include "common/memory.h"
#include "n64/drafts/lzhufdecode.h"

void ReadRomWithDoubleBufferedDma(u32 romAddress, u32 size, void *destination) {
    ResourceStreamState stream;
    OSMesg message;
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
        transferSize = (size + ROM_DMA_BUFFER_ALIGNMENT - 1) & -ROM_DMA_BUFFER_ALIGNMENT;
        osInvalDCache(dmaBanks + RESOURCE_STREAM_BANK_SIZE, transferSize);
        osPiStartDma(&g_adResourceStreamIoMessage,
                     OS_MESG_PRI_NORMAL,
                     OS_READ,
                     stream.nextRomAddress,
                     dmaBanks + (1 - stream.bank) * RESOURCE_STREAM_BANK_SIZE,
                     transferSize,
                     &g_adPiDmaCompletionQueue);
        g_nPendingResourceStreamDmaTransfers++;
        stream.nextRomAddress += stream.prefetchSize;
        stream.remainingSize -= stream.prefetchSize;
    }
    while (stream.prefetchSize) {
        s32 *pendingTransfers = &g_nPendingResourceStreamDmaTransfers;

        dmaBanks = (u8 *)g_abResourceStreamDmaBuffers;
        if (*pendingTransfers) {
            osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
            (*pendingTransfers)--;
        }
        stream.bank = 1 - stream.bank;
        stream.cursor = 0;
        stream.availableSize = stream.prefetchSize;
        transferSize = stream.remainingSize;
        if (!transferSize) {
            stream.prefetchSize = 0;
        } else {
            if (transferSize > RESOURCE_STREAM_BANK_SIZE) {
                transferSize = RESOURCE_STREAM_BANK_SIZE;
            }
            stream.prefetchSize = transferSize;
            if (transferSize) {
                transferSize =
                    (transferSize + ROM_DMA_BUFFER_ALIGNMENT - 1) & -ROM_DMA_BUFFER_ALIGNMENT;
                osInvalDCache(dmaBanks + (1 - stream.bank) * RESOURCE_STREAM_BANK_SIZE,
                              transferSize);
                osPiStartDma(&g_adResourceStreamIoMessage,
                             OS_MESG_PRI_NORMAL,
                             OS_READ,
                             stream.nextRomAddress,
                             dmaBanks + (1 - stream.bank) * RESOURCE_STREAM_BANK_SIZE,
                             transferSize,
                             &g_adPiDmaCompletionQueue);
                g_nPendingResourceStreamDmaTransfers++;
                stream.nextRomAddress += stream.prefetchSize;
                stream.remainingSize -= stream.prefetchSize;
            }
        }
        MoveOverlappingMemory(
            output, dmaBanks + stream.bank * RESOURCE_STREAM_BANK_SIZE, stream.availableSize);
        output += stream.availableSize;
    }
}
