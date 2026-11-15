#include "common/interpolate.h"

s32 InterpolateIntegersFixed12(s32 first, s32 second, s32 weight) {
    s32 weightedSecond = weight * second;
    s32 complement = INTERPOLATION_FIXED12_ONE - weight;
    s32 weightedFirst = first * complement;

    return (weightedSecond + weightedFirst) >> INTERPOLATION_FIXED12_BITS;
}
