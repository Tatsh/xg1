#include "n64/drafts/lzssdecode.h"

#include "n64/lzss.h"

void DecodeLzssStream(u32 romAddress, u8 *destination, s32 decodedSize, u32 compressedSize) {
    u8 window[LZSS_WINDOW_SIZE + LZSS_MAX_MATCH - 1];
    ResourceStreamState stream;
    OSMesg message;
    u32 transferSize;
    s32 index;
    s32 produced;
    s32 flags;
    s32 writePosition;
    s32 character;
    s32 sourcePosition;
    s32 length;
    s32 copied;

    stream.nextRomAddress = romAddress;
    stream.remainingSize = compressedSize;
    stream.bank = 0;
    stream.cursor = 0;
    stream.availableSize = 0;
    g_nPendingResourceStreamDmaTransfers = 0;
    if (compressedSize > RESOURCE_STREAM_BANK_SIZE) {
        compressedSize = RESOURCE_STREAM_BANK_SIZE;
    }
    stream.prefetchSize = compressedSize;
    if (compressedSize) {
        transferSize = (compressedSize + LZSS_DMA_ALIGNMENT - 1) & -LZSS_DMA_ALIGNMENT;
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
    for (index = LZSS_WINDOW_SIZE - LZSS_MAX_MATCH - 1; index >= 0; index--) {
        window[index] = 0;
    }
    produced = 0;
    flags = 0;
    writePosition = LZSS_WINDOW_SIZE - LZSS_MAX_MATCH;
    for (;;) {
        flags >>= 1;
        if (!(flags & LZSS_FLAGS_AVAILABLE)) {
            LZSS_READ_STREAM_BYTE(character, stream);
            if (character == RESOURCE_STREAM_END) {
                break;
            }
            flags = character | LZSS_FLAGS_REMAINING;
        }
        if (flags & LZSS_LITERAL_FLAG) {
            LZSS_READ_STREAM_BYTE(character, stream);
            if (character == RESOURCE_STREAM_END) {
                break;
            }
            window[writePosition++] = character;
            writePosition &= LZSS_HISTORY_MASK;
            *destination++ = character;
            if (++produced >= decodedSize) {
                break;
            }
        } else {
            LZSS_READ_STREAM_BYTE(sourcePosition, stream);
            if (sourcePosition == RESOURCE_STREAM_END) {
                break;
            }
            LZSS_READ_STREAM_BYTE(length, stream);
            if (length == RESOURCE_STREAM_END) {
                break;
            }
            sourcePosition |= (length & LZSS_POSITION_HIGH_MASK) << LZSS_POSITION_HIGH_SHIFT;
            length = (length & LZSS_LENGTH_MASK) + LZSS_MATCH_THRESHOLD;
            for (copied = 0; copied <= length; copied++) {
                character = window[(sourcePosition + copied) & LZSS_HISTORY_MASK];
                window[writePosition++] = character;
                writePosition &= LZSS_HISTORY_MASK;
                *destination++ = character;
                /* The original limit stops only this match, then resumes token decoding. */
                if (++produced >= decodedSize) {
                    break;
                }
            }
        }
    }
    while (g_nPendingResourceStreamDmaTransfers > 0) {
        osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
        g_nPendingResourceStreamDmaTransfers--;
    }
}
