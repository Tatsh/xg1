#include "audio.h"
#include "os.h"

#define RESAMPLE_MAX_RATIO 1.99996
#define RESAMPLE_UNITY_PITCH 32768.0f
#define RESAMPLE_SOURCE_DMEM 320
#define RESAMPLE_SAMPLE_SHIFT 1

/* shortcut: Temporary registers and a stack slot still differ; revisit expressions to match. */
Acmd *alResamplePull(void *state, s16 *output, s32 count, s32 sampleOffset, Acmd *commands) {
    register ALResampler *resampler = state;
    register ALFilter *source = resampler->filter.source;
    s16 input = RESAMPLE_SOURCE_DMEM;
    Acmd *next = commands;
    s32 inputCount;
    f32 fractionalCount;
    s32 pitch;

    if (count == 0) {
        return next;
    }
    if (resampler->unityPitch) {
        next = source->pullHandler(source, &input, count, sampleOffset, next);
        aDMEMMove(next++, input, *output, count << RESAMPLE_SAMPLE_SHIFT);
    } else {
        if (resampler->ratio > RESAMPLE_MAX_RATIO) {
            resampler->ratio = RESAMPLE_MAX_RATIO;
        }
        resampler->ratio = (s32)(resampler->ratio * RESAMPLE_UNITY_PITCH);
        resampler->ratio = resampler->ratio / RESAMPLE_UNITY_PITCH;
        fractionalCount = resampler->delta + resampler->ratio * (f32)count;
        inputCount = (s32)fractionalCount;
        resampler->delta = fractionalCount - (f32)inputCount;
        next = source->pullHandler(source, &input, inputCount, sampleOffset, next);
        pitch = (s32)(resampler->ratio * RESAMPLE_UNITY_PITCH);
        aSetBuffer(next++, A_MAIN, input, *output, count << RESAMPLE_SAMPLE_SHIFT);
        aResample(next++, resampler->first, pitch, osVirtualToPhysical(resampler->state));
        resampler->first = A_CONTINUE;
    }
    return next;
}
