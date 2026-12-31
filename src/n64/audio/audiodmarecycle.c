#include "n64/audio/audiosubmit.h"

enum { AUDIO_DMA_CACHE_RETENTION_FRAMES = 2 };

void RecycleExpiredAudioSampleDmaBlocks(void) {
    AudioDmaCacheBlock **activeHead;
    AudioDmaCacheBlock *block;
    AudioDmaCacheBlock *next;

    block = g_apAudioDmaCacheListHeads[AUDIO_DMA_ACTIVE_LIST];
    if (block != 0) {
        activeHead = g_apAudioDmaCacheListHeads;
        do {
            next = (AudioDmaCacheBlock *)block->node.next;
            if (block->lastUsedFrame + AUDIO_DMA_CACHE_RETENTION_FRAMES <
                g_dwAudioDmaFrameCounter) {
                if (activeHead[AUDIO_DMA_ACTIVE_LIST] == block) {
                    activeHead[AUDIO_DMA_ACTIVE_LIST] = next;
                }
                alUnlink(&block->node);
                if (activeHead[AUDIO_DMA_FREE_LIST] != 0) {
                    alLink(&block->node, &activeHead[AUDIO_DMA_FREE_LIST]->node);
                } else {
                    activeHead[AUDIO_DMA_FREE_LIST] = block;
                    block->node.next = 0;
                    block->node.previous = 0;
                }
            }
            block = next;
        } while (block != 0);
    }
}
