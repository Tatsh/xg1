#include "audio.h"

s32 alSaveParam(void *state, s32 parameter, void *value) {
    ALSaveFilter *filter = state;

    switch (parameter) {
    case AL_FILTER_SET_SOURCE:
        filter->filter.source = value;
        break;
    case AL_FILTER_SET_DRAM:
        filter->outputAddress = (s32)(unsigned long)value;
        break;
    }
    return 0;
}
