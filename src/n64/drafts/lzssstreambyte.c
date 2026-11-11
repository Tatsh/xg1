#include "n64/drafts/lzhufdecode.h"
#include "n64/romdmabuffered.h"

s32 ReadLzssStreamByte(ResourceStreamState *stream) {
    OSMesg message;
    u32 logicalSize;
    u32 transferSize;
    u8 *dmaBanks;
    u32 cursor;
    u32 bank;
    s32 *pendingTransfers;

    if (!stream->prefetchSize) {
        return RESOURCE_STREAM_END;
    }
    pendingTransfers = &g_nPendingResourceStreamDmaTransfers;
    if (*pendingTransfers) {
        osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
        --*pendingTransfers;
    }
    bank = 1 - stream->bank;
    logicalSize = stream->remainingSize;
    stream->cursor = 0;
    stream->bank = bank;
    stream->availableSize = stream->prefetchSize;
    if (logicalSize == 0) {
        stream->prefetchSize = 0;
    } else {
        if (logicalSize > RESOURCE_STREAM_BANK_SIZE) {
            logicalSize = RESOURCE_STREAM_BANK_SIZE;
        }
        stream->prefetchSize = logicalSize;
        if (logicalSize) {
            transferSize = (logicalSize + ROM_DMA_BUFFER_ALIGNMENT - 1) & -ROM_DMA_BUFFER_ALIGNMENT;
            dmaBanks = (u8 *)g_abResourceStreamDmaBuffers;
            osInvalDCache(dmaBanks + (1 - stream->bank) * RESOURCE_STREAM_BANK_SIZE, transferSize);
            osPiStartDma(&g_adResourceStreamIoMessage,
                         OS_MESG_PRI_NORMAL,
                         OS_READ,
                         stream->nextRomAddress,
                         dmaBanks + (1 - stream->bank) * RESOURCE_STREAM_BANK_SIZE,
                         transferSize,
                         &g_adPiDmaCompletionQueue);
            g_nPendingResourceStreamDmaTransfers++;
            stream->nextRomAddress += stream->prefetchSize;
            stream->remainingSize -= stream->prefetchSize;
        }
    }
    cursor = stream->cursor++;
    return g_abResourceStreamDmaBuffers[stream->bank][cursor];
}
