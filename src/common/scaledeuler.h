#ifndef XG1_COMMON_SCALEDEULER_H
#define XG1_COMMON_SCALEDEULER_H

/**
 * @file
 * Scaled Euler-angle transform matrix construction and its constants.
 */

#include "ultratypes.h"

/** Radians per degree used by both scaled Euler transform routines.
 * @ghidraAddress USA: 0x80096058
 */
extern const f32 g_flFixedEulerRadiansPerDegree;

/** Homogeneous unit element of the floating-point transform.
 * @ghidraAddress USA: 0x8004bf08
 */
extern const f32 g_flScaledEulerHomogeneousUnit;

/** Build a scaled Euler rotation with translation in a floating-point matrix.
 * The three rotation angles are converted from degrees, and each resulting
 * basis row receives its own scale. The final row contains the translation.
 * @param matrix Writable sixteen-element row-major affine matrix.
 * @param xDegrees Rotation about X in degrees.
 * @param yDegrees Rotation about Y in degrees.
 * @param zDegrees Rotation about Z in degrees.
 * @param scaleX First basis-row scale.
 * @param scaleY Second basis-row scale.
 * @param scaleZ Third basis-row scale.
 * @param x Translation X.
 * @param y Translation Y.
 * @param z Translation Z.
 * @pre Components and intermediate trigonometry are finite.
 * @ghidraAddress USA: 0x8005dcbc
 */
void BuildScaledEulerTransformMatrix(f32 matrix[4][4],
                                     f32 xDegrees,
                                     f32 yDegrees,
                                     f32 zDegrees,
                                     f32 scaleX,
                                     f32 scaleY,
                                     f32 scaleZ,
                                     f32 x,
                                     f32 y,
                                     f32 z);

#endif
