#ifndef XG1_COMMON_INTERPOLATE_H
#define XG1_COMMON_INTERPOLATE_H

/**
 * @file
 * Linear interpolation of integers and floats with a weight in units of 1/4096.
 */

#include "ultratypes.h"

/** Scale of the 12-bit fixed-point interpolation weight. */
enum {
    INTERPOLATION_FIXED12_BITS = 12, /*!< Number of fractional weight bits. */
    INTERPOLATION_FIXED12_ONE = 1 << INTERPOLATION_FIXED12_BITS /*!< Full second-endpoint weight. */
};

/** Interpolate signed integers with a 12-bit fractional weight.
 * The 32-bit products and sum wrap on the N64 before the arithmetic shift.
 * @param first First endpoint.
 * @param second Second endpoint.
 * @param weight Fixed-point weight; 4096 selects the second endpoint.
 * @return Signed blended value after arithmetic shifting by 12.
 * @ghidraAddress USA: 0x80056b40
 */
s32 InterpolateIntegersFixed12(s32 first, s32 second, s32 weight);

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
