#include "n64/audio/audiosubmit.h"

#include "n64/audio/audioframetask.h"
#include "n64/libultra/include/cache.h"
#include "n64/libultra/include/io.h"

enum { AUDIO_STEREO_FRAME_BYTES = 4, AUDIO_DMA_CACHE_RETENTION_FRAMES = 2 };

s32 SubmitAudioFrameAndRecycleDma(s32 unused) {
    s32 outputIndex;
    s32 i;
    s32 *frameIndex;
    s32 *taskIndex;
    u32 *dmaFrameCounter;
    OSTask **currentTask;
    AudioDmaCacheBlock *block;
    AudioDmaCacheBlock *next;

    if (g_nAudioTaskFramePending) {
        outputIndex = (g_nAudioFrameIndex - 1) % GAME_AUDIO_OUTPUT_BUFFER_COUNT;
        g_nAudioQueuedSampleCount = AI_LEN_REG / AUDIO_STEREO_FRAME_BYTES;
        osAiSetNextBuffer(g_apAudioOutputBuffers[outputIndex],
                          g_anAudioOutputSampleCounts[outputIndex] * AUDIO_STEREO_FRAME_BYTES);
        for (i = 0; i < g_nOutstandingAudioSampleDmaCount; i++) {
            osRecvMesg(&g_sAudioDmaCompletionQueue, 0, OS_MESG_NOBLOCK);
        }
        osWritebackDCacheAll();
        currentTask = &g_pCurrentAudioTask;
        osSpTaskLoad(*currentTask);
        osSpTaskStartGo(*currentTask);
        for (block = g_pActiveAudioDmaBlocks; block; block = next) {
            next = (AudioDmaCacheBlock *)block->node.next;
            if (block->lastUsedFrame + AUDIO_DMA_CACHE_RETENTION_FRAMES <
                g_dwAudioDmaFrameCounter) {
                if (g_pActiveAudioDmaBlocks == block) {
                    g_pActiveAudioDmaBlocks = next;
                }
                alUnlink(&block->node);
                if (g_pFreeAudioDmaBlocks) {
                    alLink(&block->node, &g_pFreeAudioDmaBlocks->node);
                } else {
                    g_pFreeAudioDmaBlocks = block;
                    block->node.next = 0;
                    block->node.previous = 0;
                }
            }
        }
        dmaFrameCounter = &g_dwAudioDmaFrameCounter;
        (*dmaFrameCounter)++;
        taskIndex = &g_nAudioTaskIndex;
        (*taskIndex) ^= 1;
        frameIndex = &g_nAudioFrameIndex;
        (*frameIndex)++;
        g_nOutstandingAudioSampleDmaCount = 0;
    }
    return 0;
}
