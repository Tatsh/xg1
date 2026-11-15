#include "n64/libultra/include/audio.h"

#define AUDIO_SAMPLE_ROUNDING_BIAS 0.5

enum { AUDIO_SAMPLE_ALIGNMENT = 16 };

extern const f64 g_dAudioMicrosecondsPerSecond;

s32 _timeToSamples(ALSynth *synthesizer, s32 microseconds) {
    f32 interval;

    interval = (f32)(((f64)((f32)microseconds * (f32)synthesizer->outputRate) /
                      g_dAudioMicrosecondsPerSecond) +
                     AUDIO_SAMPLE_ROUNDING_BIAS);
    return ((s32)interval) & ~(AUDIO_SAMPLE_ALIGNMENT - 1);
}
