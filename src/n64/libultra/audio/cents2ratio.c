#include "n64/libultra/include/audio.h"

f32 alCents2Ratio(s32 cents) {
    f32 ratio;
    f32 step;

    ratio = 1.0f;
    if (cents >= 0) {
        step = g_flPositiveCentPitchRatio;
    } else {
        step = g_flNegativeCentPitchRatio;
        cents = (s32)(0U - (u32)cents);
    }
    while (cents) {
        if (cents & 1) {
            ratio *= step;
        }
        step *= step;
        cents >>= 1;
    }
    return ratio;
}
