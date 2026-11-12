#include "common/lzhuftree.h"

void InitializeLzhufTree(void) {
    s16 node;
    s16 child;

    for (child = 0; child < LZHUF_SYMBOL_COUNT; child++) {
        g_awLzhufNodeFrequencies[child] = LZHUF_INITIAL_FREQUENCY;
        g_awLzhufNodeChildren[child] = child + LZHUF_TREE_SIZE;
        g_anLzhufNodeParents[child + LZHUF_TREE_SIZE] = child;
    }
    for (child = 0, node = LZHUF_SYMBOL_COUNT; node < LZHUF_TREE_SIZE;
         node++, child += LZHUF_CHILD_PAIR_SIZE) {
        g_awLzhufNodeFrequencies[node] =
            g_awLzhufNodeFrequencies[child] + g_awLzhufNodeFrequencies[child + 1];
        g_anLzhufNodeParents[child] = node;
        g_awLzhufNodeChildren[node] = child;
        g_anLzhufNodeParents[child + 1] = node;
    }
    g_awLzhufNodeFrequencies[LZHUF_TREE_SIZE] = LZHUF_FREQUENCY_SENTINEL;
    g_anLzhufNodeParents[LZHUF_ROOT] = 0;
}
