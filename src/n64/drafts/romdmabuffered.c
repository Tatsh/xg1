#include "n64/romdmabuffered.h"

#include "common/memory.h"
#include "n64/drafts/lzhufdecode.h"

void ReadRomWithDoubleBufferedDma(u32 romAddress, u32 size, void *destination) {
    ResourceStreamState stream;
    OSMesg message;
    u8 *output = destination;
    u32 transferSize;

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
        transferSize = (size + ROM_DMA_BUFFER_ALIGNMENT - 1) & -ROM_DMA_BUFFER_ALIGNMENT;
        osInvalDCache(g_abResourceStreamDmaBuffers[0] + RESOURCE_STREAM_BANK_SIZE, transferSize);
        osPiStartDma(&g_adResourceStreamIoMessage,
                     OS_MESG_PRI_NORMAL,
                     OS_READ,
                     stream.nextRomAddress,
                     g_abResourceStreamDmaBuffers[1 - stream.bank],
                     transferSize,
                     &g_adPiDmaCompletionQueue);
        g_nPendingResourceStreamDmaTransfers++;
        stream.nextRomAddress += stream.prefetchSize;
        stream.remainingSize -= stream.prefetchSize;
    }
    while (stream.prefetchSize) {
        if (g_nPendingResourceStreamDmaTransfers) {
            osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
            g_nPendingResourceStreamDmaTransfers--;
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
                osInvalDCache(g_abResourceStreamDmaBuffers[1 - stream.bank], transferSize);
                osPiStartDma(&g_adResourceStreamIoMessage,
                             OS_MESG_PRI_NORMAL,
                             OS_READ,
                             stream.nextRomAddress,
                             g_abResourceStreamDmaBuffers[1 - stream.bank],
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
