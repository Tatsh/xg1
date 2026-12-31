#include "n64/resource/lzhufbyte.h"

#include "n64/resource/lzhufbits.h"

static __inline__ s32 DecodeLzhufCharacter(void) {
    u16 node;
    s16 symbol;
    s16 updateNode;
    s16 frequency;
    s16 swapNode;
    s16 oldChild;
    u16 newChild;
    u32 inputByte;

    node = g_awLzhufNodeChildren[LZHUF_ROOT];
    while (node < LZHUF_TREE_SIZE) {
        REFILL_LZHUF_BITS(s32);
        inputByte = g_wLzhufInputBitBuffer;
        node += inputByte >> 15;
        node = g_awLzhufNodeChildren[node];
        g_wLzhufInputBitBuffer = inputByte << 1;
        g_bLzhufInputBitCount--;
    }
    node -= LZHUF_TREE_SIZE;
    symbol = node;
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
    return (s16)node;
}

static __inline__ s32 DecodeLzhufByte(void) {
    s32 inputBits;

    while (g_bLzhufInputBitCount <= 8) {
        s32 positionByte;
        ResourceStreamState *input = g_pLzhufStreamTransferState;
        if (input->cursor >= input->availableSize) {
            positionByte = ReadLzssStreamByte(input);
        } else {
            positionByte = g_abResourceStreamDmaBuffers[input->bank][input->cursor++];
        }
        inputBits = (s16)positionByte;
        inputBits = inputBits == RESOURCE_STREAM_END ? 0 : inputBits;
        g_wLzhufInputBitBuffer |= inputBits << (8 - g_bLzhufInputBitCount);
        g_bLzhufInputBitCount += 8;
    }
    inputBits = g_wLzhufInputBitBuffer >> 8;
    g_wLzhufInputBitBuffer <<= 8;
    g_bLzhufInputBitCount -= 8;
    return inputBits;
}

static __inline__ s32 DecodeLzhufPosition(void) {
    u16 prefix;
    u16 remainingBits;
    u16 highDistance;
    u32 inputByte;

    prefix = DecodeLzhufByte();
    highDistance = g_abLzhufPositionCodes[prefix] << LZHUF_POSITION_LOW_BITS;
    remainingBits = g_abLzhufPositionLengths[prefix];
    remainingBits -= 2;
    while (remainingBits--) {
        REFILL_LZHUF_BITS(s32);
        inputByte = g_wLzhufInputBitBuffer;
        g_wLzhufInputBitBuffer = inputByte << 1;
        g_bLzhufInputBitCount--;
        prefix = (inputByte >> 15) | (prefix << 1);
    }
    return highDistance | (prefix & LZHUF_POSITION_LOW_MASK);
}

s16 DecodeNextLzhufByte(void) {
    s16 character = 0;
    s32 position;

    if (g_nLzhufMatchBytesEmitted == g_nLzhufMatchLength) {
        character = DecodeLzhufCharacter();
        if (character < LZHUF_LITERAL_COUNT) {
            g_abLzhufByteWindow[g_nLzhufDictionaryWriteIndex++] = character;
            g_nLzhufDictionaryWriteIndex &= LZHUF_WINDOW_SIZE - 1;
        } else {
            position = DecodeLzhufPosition();
            g_nLzhufMatchLength = character - (LZHUF_LITERAL_COUNT - LZHUF_MATCH_THRESHOLD - 1);
            g_nLzhufMatchBytesEmitted = 0;
            g_nLzhufMatchSourceIndex =
                (g_nLzhufDictionaryWriteIndex - position - 1) & (LZHUF_WINDOW_SIZE - 1);
        }
    }
    if (g_nLzhufMatchBytesEmitted < g_nLzhufMatchLength) {
        character = g_abLzhufByteWindow[(g_nLzhufMatchSourceIndex + g_nLzhufMatchBytesEmitted) &
                                        (LZHUF_WINDOW_SIZE - 1)];
        g_abLzhufByteWindow[g_nLzhufDictionaryWriteIndex++] = character;
        g_nLzhufDictionaryWriteIndex &= LZHUF_WINDOW_SIZE - 1;
        g_nLzhufMatchBytesEmitted++;
    }
    return character;
}
