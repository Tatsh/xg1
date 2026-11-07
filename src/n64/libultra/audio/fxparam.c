#include "audio.h"

s32 alFxParam(void *state, s32 parameter, void *value) {
    ALFilter *filter = state;

    if (parameter == AL_FILTER_SET_SOURCE) {
        filter->source = value;
    }
    return 0;
}
