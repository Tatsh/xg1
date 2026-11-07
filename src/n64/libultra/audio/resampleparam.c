#include "audio.h"

s32 alResampleParam(void *state, s32 parameter, void *value) {
    ALResampler *resampler = state;
    f32 *pitch;
    s32 pitchBits;

    switch (parameter) {
    case AL_FILTER_SET_SOURCE:
        resampler->filter.source = value;
        break;
    case AL_FILTER_RESET:
        resampler->first = A_INIT;
        resampler->motion = AL_STOPPED;
        resampler->unityPitch = 0;
        resampler->delta = 0.0f;
        if (resampler->filter.source) {
            resampler->filter.source->parameterHandler(
                resampler->filter.source, AL_FILTER_RESET, 0);
        }
        break;
    case AL_FILTER_START:
        resampler->motion = AL_PLAYING;
        if (resampler->filter.source) {
            resampler->filter.source->parameterHandler(
                resampler->filter.source, AL_FILTER_START, 0);
        }
        break;
    case AL_FILTER_SET_PITCH:
        pitchBits = (s32)(unsigned long)value;
        pitch = (f32 *)&pitchBits;
        resampler->ratio = *pitch;
        break;
    case AL_FILTER_SET_UNITY_PITCH:
        resampler->unityPitch = 1;
        break;
    default:
        if (resampler->filter.source) {
            resampler->filter.source->parameterHandler(resampler->filter.source, parameter, value);
        }
        break;
    }
    return 0;
}
