#include "audio.h"

s32 alFxParam(ALFilter *filter, s32 parameter, ALFilter *source) {
    if (parameter == 1) {
        filter->source = source;
    }
    return 0;
}
