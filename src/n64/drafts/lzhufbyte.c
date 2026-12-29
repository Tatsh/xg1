#include "lzhufbyte.h"

#include "n64/lzhufbits.h"

s16 DecodeNextLzhufByte(void) {
    s16 character = 0;
    u16 node;
    s16 symbol;
    s16 updateNode;
    s16 frequency;
    s16 swapNode;
    s16 oldChild;
    u16 newChild;
    u16 prefix;
    u16 remainingBits;
    s32 highDistance;
    u32 inputByte;

    if (g_nLzhufMatchBytesEmitted == g_nLzhufMatchLength) {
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
            g_abLzhufByteWindow[g_nLzhufDictionaryWriteIndex++] = character;
            g_nLzhufDictionaryWriteIndex &= LZHUF_WINDOW_SIZE - 1;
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
            g_nLzhufMatchLength = character - (LZHUF_LITERAL_COUNT - LZHUF_MATCH_THRESHOLD - 1);
            g_nLzhufMatchBytesEmitted = 0;
            g_nLzhufMatchSourceIndex = (g_nLzhufDictionaryWriteIndex -
                                        (highDistance | (prefix & LZHUF_POSITION_LOW_MASK)) - 1) &
                                       (LZHUF_WINDOW_SIZE - 1);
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
