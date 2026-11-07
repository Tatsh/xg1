#include "audio.h"

s32 alEnvmixerParam(void *state, s32 parameter, void *value) {
    ALEnvMixer *mixer = state;

    switch (parameter) {
    case AL_FILTER_ADD_UPDATE:
        if (mixer->controlTail) {
            mixer->controlTail->next = value;
        } else {
            mixer->controlList = value;
        }
        mixer->controlTail = value;
        break;
    case AL_FILTER_RESET:
        mixer->first = A_INIT;
        mixer->motion = AL_STOPPED;
        mixer->volume = 1;
        if (mixer->filter.source) {
            mixer->filter.source->parameterHandler(mixer->filter.source, AL_FILTER_RESET, value);
        }
        break;
    case AL_FILTER_START:
        mixer->motion = AL_PLAYING;
        if (mixer->filter.source) {
            mixer->filter.source->parameterHandler(mixer->filter.source, AL_FILTER_START, value);
        }
        break;
    case AL_FILTER_SET_SOURCE:
        mixer->filter.source = value;
        break;
    default:
        if (mixer->filter.source) {
            mixer->filter.source->parameterHandler(mixer->filter.source, parameter, value);
        }
        break;
    }
    return 0;
}
