#include "common/lzhuftree.h"
#include "common/memory.h"

void RebuildLzhufTree(void) {
    s16 i, j, k;
    u16 frequency;
    u16 count;

    for (j = 0, i = 0; i < LZHUF_TREE_SIZE; i++) {
        if ((s16)g_awLzhufNodeChildren[i] >= LZHUF_TREE_SIZE) {
            g_awLzhufNodeFrequencies[j] = (g_awLzhufNodeFrequencies[i] + 1) / 2;
            g_awLzhufNodeChildren[j] = g_awLzhufNodeChildren[i];
            j++;
        }
    }
    for (i = 0, j = LZHUF_SYMBOL_COUNT; j < LZHUF_TREE_SIZE; i += 2, j++) {
        k = i + 1;
        frequency = g_awLzhufNodeFrequencies[j] =
            g_awLzhufNodeFrequencies[i] + g_awLzhufNodeFrequencies[k];
        for (k = j - 1; frequency < g_awLzhufNodeFrequencies[k]; k--) {
        }
        k++;
        count = (j - k) * sizeof(u16);
        MoveOverlappingMemory(
            (u8 *)&g_awLzhufNodeFrequencies[k + 1], (u8 *)&g_awLzhufNodeFrequencies[k], count);
        g_awLzhufNodeFrequencies[k] = frequency;
        MoveOverlappingMemory(
            (u8 *)&g_awLzhufNodeChildren[k + 1], (u8 *)&g_awLzhufNodeChildren[k], count);
        g_awLzhufNodeChildren[k] = i;
    }
    for (i = 0; i < LZHUF_TREE_SIZE; i++) {
        k = g_awLzhufNodeChildren[i];
        if (k >= LZHUF_TREE_SIZE) {
            g_anLzhufNodeParents[k] = i;
        } else {
            g_anLzhufNodeParents[k] = g_anLzhufNodeParents[k + 1] = i;
        }
    }
}
