#ifndef XG1_COMMON_INTERPOLATE_H
#define XG1_COMMON_INTERPOLATE_H

#include "ultratypes.h"

/** Double-precision full interpolation weight, 4096.
 * @ghidraAddress USA: 0x8004bcd8
 */
extern const f64 g_dInterpolationWeightScale;

/** Reciprocal of the full interpolation weight, 1/4096.
 * @ghidraAddress USA: 0x8004bce0
 */
extern const f64 g_dInterpolationWeightReciprocal;

/** Interpolate two floats with a weight in units of 1/4096.
 * The second weighted term is rounded to float before both terms are added in double precision.
 * @param first Value used when weight is zero.
 * @param second Value used when weight is 4096.
 * @param weight Fixed-scale interpolation weight, represented as a float.
 * @return Interpolated float; weights outside zero through 4096 extrapolate.
 * @ghidraAddress USA: 0x80056b64
 */
f32 InterpolateFloatWith4096Weight(f32 first, f32 second, f32 weight);

#endif
