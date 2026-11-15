#include "common/interpolate.h"

f32 InterpolateFloatWith4096Weight(f32 first, f32 second, f32 weight) {
    f32 weightedSecond;
    f64 weightedFirst;

    weightedSecond = weight * second;
    weightedFirst = (f64)first * (g_dInterpolationWeightScale - (f64)weight);
    return (f32)(((f64)weightedSecond + weightedFirst) * g_dInterpolationWeightReciprocal);
}
