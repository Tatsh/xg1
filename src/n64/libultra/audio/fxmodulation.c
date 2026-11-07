#include "audio.h"

f32 AdvanceEffectTriangleModulation(ALDelay *delay, s32 sampleCount) {
    f32 value;

    delay->rsval += delay->rsinc * sampleCount;
    delay->rsval = delay->rsval > 2.0 ? delay->rsval - 4.0 : delay->rsval;
    value = delay->rsval;
    if (value < 0.0f) {
        value = -value;
    }
    value -= 1.0;
    return delay->rsgain * value;
}
