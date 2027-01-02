#ifndef XG1_COMMON_VIEWROTATION_H
#define XG1_COMMON_VIEWROTATION_H

/**
 * @file
 * View rotation matrix construction from a direction and an up vector, with its fallback
 * constants.
 */

#include "ultratypes.h"

/** Unit X component, exactly one, substituted when direction crossed with up is zero.
 * @ghidraAddress USA: 0x8004bcbc
 */
extern const f32 g_flViewRotationRightFallbackX;
/** Unit X component, exactly one, substituted when the recomputed up vector is zero.
 * @ghidraAddress USA: 0x8004bcc0
 */
extern const f32 g_flViewRotationUpFallbackX;
/** Unit homogeneous matrix element, exactly one.
 * @ghidraAddress USA: 0x8004bcc4
 */
extern const f32 g_flViewRotationHomogeneousUnit;

/** Build a transposed direction/up basis with zero translation.
 * Negate both input vectors and cross direction with up to form right. An exactly zero right
 * vector substitutes positive X. Recompute up as direction crossed with right, substituting
 * positive X when exactly zero. Normalise all three vectors independently with single-precision
 * squared lengths and square roots. Write right, up, and negated direction into the first three
 * columns. Set the other six affine elements to positive zero and the homogeneous element to one.
 * The input direction is never repaired; zero direction can produce nonfinite normalised values.
 * Parallel inputs can produce repeated basis axes rather than an orthogonal matrix.
 * @param matrix Writable, float-aligned storage for sixteen elements.
 * @param directionX Direction X component.
 * @param directionY Direction Y component.
 * @param directionZ Direction Z component.
 * @param upX Up-vector X component.
 * @param upY Up-vector Y component.
 * @param upZ Up-vector Z component.
 * @pre Floating-point exception handling permits the requested arithmetic. Finite products and
 * finite, nonzero squared lengths are sufficient for finite normalised components.
 * @ghidraAddress USA: 0x8005649c
 */
void BuildViewRotationFromDirectionAndUp(
    f32 matrix[4][4], f32 directionX, f32 directionY, f32 directionZ, f32 upX, f32 upY, f32 upZ);

#endif
