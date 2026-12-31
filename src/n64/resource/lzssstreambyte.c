#include "n64/resource/lzhufdecode.h"
#include "n64/resource/romdmabuffered.h"

s32 ReadLzssStreamByte(ResourceStreamState *stream) {
    OSMesg message;
    u32 logicalSize;
    u32 transferSize;
    u8 *dmaBanks;
    u32 cursor;
    u32 bank;
    u32 romAddress;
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
    stream->cursor = 0;
    stream->bank = bank;
    stream->availableSize = stream->prefetchSize;
    if (stream->remainingSize == 0) {
        stream->prefetchSize = 0;
    } else {
        logicalSize = stream->remainingSize;
        if (logicalSize > RESOURCE_STREAM_BANK_SIZE) {
            logicalSize = RESOURCE_STREAM_BANK_SIZE;
        }
        stream->prefetchSize = logicalSize;
        if (logicalSize) {
            transferSize = (logicalSize + ROM_DMA_BUFFER_ALIGNMENT - 1) & -ROM_DMA_BUFFER_ALIGNMENT;
            dmaBanks = (u8 *)g_abResourceStreamDmaBuffers;
            osInvalDCache(dmaBanks + (1 - stream->bank) * RESOURCE_STREAM_BANK_SIZE, transferSize);
            romAddress = stream->nextRomAddress;
            osPiStartDma(&g_adResourceStreamIoMessage,
                         OS_MESG_PRI_NORMAL,
                         OS_READ,
                         romAddress,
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
