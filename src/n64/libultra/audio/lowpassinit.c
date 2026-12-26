#include "audio.h"

enum { LOW_PASS_COEFFICIENT_SCALE = 1 << 14, LOW_PASS_CUTOFF_FRACTION_BITS = 15 };

void init_lpfilter(ALLowPass *filter) {
    s32 scaledCutoff = filter->fc * LOW_PASS_COEFFICIENT_SCALE;
    s16 coefficient = scaledCutoff >> LOW_PASS_CUTOFF_FRACTION_BITS;
    s32 index;
    f64 power;
    f64 ratio;

    filter->fgain = LOW_PASS_COEFFICIENT_SCALE - coefficient;
    filter->first = A_INIT;
    for (index = 0; index < AL_LOWPASS_COEFFICIENT_COUNT / 2; index++) {
        filter->fcvec.fccoef[index] = 0;
    }
    filter->fcvec.fccoef[index++] = coefficient;
    ratio = (f64)coefficient / LOW_PASS_COEFFICIENT_SCALE;
    power = ratio;
    for (; index < AL_LOWPASS_COEFFICIENT_COUNT; index++) {
        power *= ratio;
        filter->fcvec.fccoef[index] = power * LOW_PASS_COEFFICIENT_SCALE;
    }
}
