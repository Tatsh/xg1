#ifndef XG1_N64_DRAFTS_FIXEDSCALEDEULER_H
#define XG1_N64_DRAFTS_FIXEDSCALEDEULER_H

#include "n64/libultra/include/gu.h"

/** Radians per degree used by the fixed scaled Euler transform.
 * @ghidraAddress USA: 0x80096058
 */
extern const f32 g_flFixedEulerRadiansPerDegree;

/** Unit element in the transform's homogeneous matrix row.
 * @ghidraAddress USA: 0x8004bf0c
 */
extern const f32 g_flFixedEulerHomogeneousUnit;

/** Build a scaled Euler transform and pack it as an RSP 16.16 matrix.
 * Form the X, Y, and Z angles in radians, then scale the three basis rows
 * independently. The final row holds the requested translation and a unit
 * homogeneous element.
 * @param matrix Writable, eight-byte-aligned 64-byte output matrix.
 * @param xDegrees Rotation about X in degrees.
 * @param yDegrees Rotation about Y in degrees.
 * @param zDegrees Rotation about Z in degrees.
 * @param scaleX First basis-row scale.
 * @param scaleY Second basis-row scale.
 * @param scaleZ Third basis-row scale.
 * @param x Translation X.
 * @param y Translation Y.
 * @param z Translation Z.
 * @pre Intermediate trigonometry is finite and matrix elements fit signed 16.16.
 * @ghidraAddress USA: 0x8005de84
 */
void BuildFixedScaledEulerTransform(Mtx *matrix,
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
