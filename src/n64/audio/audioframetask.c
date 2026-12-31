#include "n64/audio/audioframetask.h"

#include "n64/audio/musicplayback.h"
#include "n64/audio/sound.h"
#include "n64/libultra/include/audioframe.h"
#include "n64/libultra/include/sptask.h"
#include "n64/runtime/breakpoint.h"

enum {
    AUDIO_FRAME_SAMPLE_BIAS = 40,
    AUDIO_OUTPUT_BOUNDARY_BYTES = 8192,
    AUDIO_STEREO_CHANNEL_COUNT = 2
};

void BuildNextAudioFrameTask(void) {
    s32 outputIndex;
    s32 commandCount;
    Acmd *end;
    OSTask_t *task;
    u64 *volatile *commandBase;

    g_pCurrentAudioTask = g_apAudioTasks[g_nAudioTaskIndex];
    g_pAudioCommandWriteCursor = (Acmd *)g_pAudioCommandBufferBase;
    outputIndex = g_nAudioFrameIndex % GAME_AUDIO_OUTPUT_BUFFER_COUNT;
    g_nAudioTaskFramePending = 1;
    g_pAudioPhysicalOutputSampleBuffer =
        (s16 *)osVirtualToPhysical(g_apAudioOutputBuffers[outputIndex]);
    g_anAudioOutputSampleCounts[outputIndex] =
        ((g_nAudioNominalFrameSampleCount - g_nAudioQueuedSampleCount + AUDIO_FRAME_SAMPLE_BIAS) &
         -GAME_AUDIO_SAMPLE_ALIGNMENT) +
        GAME_AUDIO_SAMPLE_ALIGNMENT;
    if (g_anAudioOutputSampleCounts[outputIndex] < g_nAudioMinimumFrameSampleCount) {
        g_anAudioOutputSampleCounts[outputIndex] = g_nAudioMinimumFrameSampleCount;
    }
    if (((u32)(g_apAudioOutputBuffers[outputIndex] +
               g_anAudioOutputSampleCounts[outputIndex] * AUDIO_STEREO_CHANNEL_COUNT) &
         (AUDIO_OUTPUT_BOUNDARY_BYTES - 1)) == 0) {
        g_anAudioOutputSampleCounts[outputIndex] += GAME_AUDIO_SAMPLE_ALIGNMENT;
    }
    end = alAudioFrame(g_pAudioCommandWriteCursor,
                       &commandCount,
                       g_pAudioPhysicalOutputSampleBuffer,
                       g_anAudioOutputSampleCounts[outputIndex]);
    g_pAudioCommandWriteCursor = end;
    if ((u32)end > (u32)g_pAudioCommandBufferBase + GAME_AUDIO_COMMAND_BYTES) {
        N64_DEBUG_BREAK();
    }
    task = &g_pCurrentAudioTask->t;
    task->type = M_AUDTASK;
    task->ucode_boot = g_adRspBootMicrocode;
    task->ucode_boot_size = (u8 *)g_adRspDefaultGraphicsTextMicrocode - (u8 *)g_adRspBootMicrocode;
    task->ucode = g_adRspAudioTextMicrocode;
    task->flags = 0;
    task->ucode_data = g_adRspAudioDataMicrocode;
    task->ucode_size = SP_UCODE_SIZE;
    task->ucode_data_size =
        (g_adRspDefaultGraphicsDataMicrocode - g_adRspAudioDataMicrocode) * sizeof(u64);
    commandBase = &g_pAudioCommandBufferBase;
    task->data_ptr = *commandBase;
    task->data_size = ((u64 *)end - *commandBase) * sizeof(u64);
    UpdateMusicPlaybackAndFade();
    UpdateSoundEffectSlots();
}
