#include "audio.h"

s32 alSaveParam(ALSaveFilter *filter, s32 parameter, void *value) {
    switch (parameter) {
    case 1:
        filter->filter.source = value;
        break;
    case 6:
        filter->outputBuffer = value;
        break;
    }
    return 0;
}
