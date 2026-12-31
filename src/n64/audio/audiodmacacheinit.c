#include "common/memory.h"
#include "n64/audio/audioinit.h"
#include "n64/audio/audiosubmit.h"

enum { AUDIO_SAMPLE_DMA_INITIAL_BUFFER_COUNT = 47, AUDIO_SAMPLE_DMA_INITIAL_BUFFER_BYTES = 1024 };

ALDmaProcedure *InitializeAudioSampleDmaCache(void *state) {
    AudioDmaCacheBlock *block;
    AudioDmaCacheBlock *next;
    s32 index;

    if (!g_bAudioDmaCacheInitialized) {
        g_pFreeAudioDmaBlocks = g_adAudioDmaCacheBlocks;
        index = 0;
        block = g_adAudioDmaCacheBlocks;
        next = block + 1;
        do {
            alLink(&next->node, &block->node);
            block->data = AllocateMainResourceArena(AUDIO_SAMPLE_DMA_INITIAL_BUFFER_BYTES);
            block++;
            next++;
        } while (++index < AUDIO_SAMPLE_DMA_INITIAL_BUFFER_COUNT);
        g_bAudioDmaCacheInitialized = 1;
    }
    *(void **)state = &g_bAudioDmaCacheInitialized;
    return GetCachedAudioSampleDmaAddress;
}
