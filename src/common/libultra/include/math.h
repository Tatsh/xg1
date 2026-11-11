#ifndef XG1_MATH_H
#define XG1_MATH_H

#include "ultratypes.h"

/**
 * Evaluate sine using the SDK's double-precision polynomial and range reduction.
 * Tiny arguments return unchanged; large finite values and infinities return positive zero.
 * NaN arguments return the SDK quiet NaN constant.
 * @param angle Angle in radians.
 * @return Single-precision sine approximation.
 * @ghidraAddress USA: 0x8007ddf0
 */
f32 sinf(f32 angle);

/** @ghidraAddress USA: 0x8007c610 */
f32 cosf(f32 angle);

#endif
