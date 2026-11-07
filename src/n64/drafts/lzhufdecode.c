#include "lzhufdecode.h"

#define REFILL_LZHUF_BITS(byteType)                                                                \
    while (g_bLzhufInputBitCount <= 8) {                                                           \
        s32 inputByte;                                                                             \
        ResourceStreamState *input = g_pLzhufStreamTransferState;                                  \
        if (input->cursor >= input->availableSize) {                                               \
            inputByte = ReadLzssStreamByte(input);                                                 \
        } else {                                                                                   \
            inputByte = g_abResourceStreamDmaBuffers[input->bank][input->cursor++];                \
        }                                                                                          \
        inputByte = (byteType)inputByte;                                                           \
        inputByte = (s16)inputByte == RESOURCE_STREAM_END ? 0 : inputByte;                         \
        g_wLzhufInputBitBuffer |= (s16)inputByte << (8 - g_bLzhufInputBitCount);                   \
        g_bLzhufInputBitCount += 8;                                                                \
    }

void DecodeLzhufStream(u32 romAddress, void *destination, u32 decodedSize) {
    u8 window[LZHUF_WINDOW_SIZE + LZHUF_MAX_MATCH - 1];
    ResourceStreamState stream;
    OSMesg message;
    u8 *output = destination;
    s16 index;
    s32 writePosition;
    u32 produced;
    u16 node;
    s16 symbol;
    s32 character;
    s16 updateNode;
    s16 frequency;
    s16 swapNode;
    s16 oldChild;
    u16 newChild;
    u16 prefix;
    u16 remainingBits;
    s32 highDistance;
    u16 sourcePosition;
    s16 length;

    stream.nextRomAddress = romAddress;
    g_pLzhufStreamTransferState = &stream;
    stream.remainingSize = (u32)-1;
    stream.bank = 0;
    stream.cursor = 0;
    stream.availableSize = 0;
    g_nPendingResourceStreamDmaTransfers = 0;
    stream.prefetchSize = RESOURCE_STREAM_BANK_SIZE;
    osInvalDCache(g_abResourceStreamDmaBuffers[0] + RESOURCE_STREAM_BANK_SIZE,
                  RESOURCE_STREAM_BANK_SIZE);
    osPiStartDma(&g_adResourceStreamIoMessage,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 stream.nextRomAddress,
                 g_abResourceStreamDmaBuffers[1 - stream.bank],
                 RESOURCE_STREAM_BANK_SIZE,
                 &g_adPiDmaCompletionQueue);
    g_nPendingResourceStreamDmaTransfers++;
    stream.nextRomAddress += stream.prefetchSize;
    stream.remainingSize -= stream.prefetchSize;
    InitializeLzhufTree();
    g_wLzhufInputBitBuffer = 0;
    g_bLzhufInputBitCount = 0;
    for (index = 0; index < LZHUF_WINDOW_SIZE - LZHUF_MAX_MATCH; index++) {
        window[index] = 0;
    }
    writePosition = LZHUF_WINDOW_SIZE - LZHUF_MAX_MATCH;
    produced = 0;
    while (produced < decodedSize) {
        node = g_awLzhufNodeChildren[LZHUF_ROOT];
        while (node < LZHUF_TREE_SIZE) {
            REFILL_LZHUF_BITS(s32);
            node += g_wLzhufInputBitBuffer >> 15;
            node = g_awLzhufNodeChildren[node];
            g_wLzhufInputBitBuffer <<= 1;
            g_bLzhufInputBitCount--;
        }
        symbol = node - LZHUF_TREE_SIZE;
        if (g_awLzhufNodeFrequencies[LZHUF_ROOT] == LZHUF_REBUILD_FREQUENCY) {
            RebuildLzhufTree();
        }
        updateNode = g_anLzhufNodeParents[symbol + LZHUF_TREE_SIZE];
        do {
            frequency = ++g_awLzhufNodeFrequencies[updateNode];
            if (frequency > g_awLzhufNodeFrequencies[swapNode = updateNode + 1]) {
                while (g_awLzhufNodeFrequencies[++swapNode] < frequency) {
                }
                swapNode--;
                g_awLzhufNodeFrequencies[updateNode] = g_awLzhufNodeFrequencies[swapNode];
                g_awLzhufNodeFrequencies[swapNode] = frequency;
                oldChild = g_awLzhufNodeChildren[updateNode];
                g_anLzhufNodeParents[oldChild] = swapNode;
                if (oldChild < LZHUF_TREE_SIZE) {
                    g_anLzhufNodeParents[oldChild + 1] = swapNode;
                }
                newChild = g_awLzhufNodeChildren[swapNode];
                g_awLzhufNodeChildren[swapNode] = oldChild;
                g_anLzhufNodeParents[(s16)newChild] = updateNode;
                if ((s16)newChild < LZHUF_TREE_SIZE) {
                    g_anLzhufNodeParents[(s16)newChild + 1] = updateNode;
                }
                g_awLzhufNodeChildren[updateNode] = newChild;
                updateNode = swapNode;
            }
            updateNode = g_anLzhufNodeParents[updateNode];
        } while (updateNode != 0);
        character = symbol;
        if (character < LZHUF_LITERAL_COUNT) {
            *output++ = character;
            window[writePosition] = character;
            writePosition = (writePosition + 1) & (LZHUF_WINDOW_SIZE - 1);
            produced++;
        } else {
            REFILL_LZHUF_BITS(s16);
            prefix = g_wLzhufInputBitBuffer >> 8;
            g_wLzhufInputBitBuffer <<= 8;
            g_bLzhufInputBitCount -= 8;
            highDistance = g_abLzhufPositionCodes[prefix] << LZHUF_POSITION_LOW_BITS;
            remainingBits = g_abLzhufPositionLengths[prefix] - 2;
            if (remainingBits != 0) {
                remainingBits--;
                do {
                    REFILL_LZHUF_BITS(s32);
                    prefix = (prefix << 1) | (g_wLzhufInputBitBuffer >> 15);
                    g_wLzhufInputBitBuffer <<= 1;
                    g_bLzhufInputBitCount--;
                } while (remainingBits--);
            }
            sourcePosition =
                (writePosition - (highDistance | (prefix & LZHUF_POSITION_LOW_MASK)) - 1) &
                (LZHUF_WINDOW_SIZE - 1);
            length = character - (LZHUF_LITERAL_COUNT - LZHUF_MATCH_THRESHOLD - 1);
            /* The original copies complete matches even beyond decodedSize. */
            for (index = 0; index < length; index++) {
                u8 value = window[(sourcePosition + index) & (LZHUF_WINDOW_SIZE - 1)];
                *output++ = value;
                window[writePosition] = value;
                writePosition = (writePosition + 1) & (LZHUF_WINDOW_SIZE - 1);
                produced++;
            }
        }
    }
    while (g_nPendingResourceStreamDmaTransfers > 0) {
        osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
        g_nPendingResourceStreamDmaTransfers--;
    }
}
