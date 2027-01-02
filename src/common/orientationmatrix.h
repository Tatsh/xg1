#ifndef XG1_COMMON_ORIENTATIONMATRIX_H
#define XG1_COMMON_ORIENTATIONMATRIX_H

/**
 * @file
 * Orientation matrix construction from a direction and an up vector, with its fallback constants.
 */

#include "ultratypes.h"

/** Positive Z substituted for an exactly zero negated direction.
 * @ghidraAddress USA: 0x8004bc9c
 */
extern const f32 g_flOrientationMatrixDirectionFallbackZ;
/** Positive Y substituted for an exactly zero negated up vector.
 * @ghidraAddress USA: 0x8004bca0
 */
extern const f32 g_flOrientationMatrixUpFallbackY;
/** Positive X substituted for an exactly zero initial cross product.
 * @ghidraAddress USA: 0x8004bca4
 */
extern const f32 g_flOrientationMatrixCrossFallbackX;
/** Double increment added to negated up Z during the second degeneracy check.
 * @ghidraAddress USA: 0x8004bca8
 */
extern const f64 g_dOrientationMatrixUpPerturbation;
/** Positive X substituted if the perturbed cross product is exactly zero.
 * @ghidraAddress USA: 0x8004bcb0
 */
extern const f32 g_flOrientationMatrixPerturbedCrossFallbackX;
/** Positive X substituted for an exactly zero recomputed up vector.
 * @ghidraAddress USA: 0x8004bcb4
 */
extern const f32 g_flOrientationMatrixRecomputedUpFallbackX;
/** Unit homogeneous matrix element.
 * @ghidraAddress USA: 0x8004bcb8
 */
extern const f32 g_flOrientationMatrixHomogeneousUnit;

/**
 * Build a floating-point direction/up orientation with zero translation.
 * Negate both vectors. Exactly zero direction substitutes positive Z; exactly zero up
 * substitutes positive Y. Their cross product forms the first row, substituting positive X
 * if zero. Preserve the subsequent degeneracy test and its double-precision up-Z perturbation.
 * Form the second row by crossing direction with the first row, again substituting positive X
 * if zero. Normalise all three rows independently. Degenerate inputs may repeat basis axes.
 * @param matrix Writable storage for sixteen floating-point elements.
 * @param directionX Direction X component.
 * @param directionY Direction Y component.
 * @param directionZ Direction Z component.
 * @param upX Up-vector X component.
 * @param upY Up-vector Y component.
 * @param upZ Up-vector Z component.
 * @pre Inputs and intermediate arithmetic are finite. Squared basis lengths after fallback
 * neither overflow nor underflow to zero. Output is aligned for float access.
 * @ghidraAddress USA: 0x800560bc
 */
void BuildDirectionUpOrientationMatrixF(
    f32 matrix[4][4], f32 directionX, f32 directionY, f32 directionZ, f32 upX, f32 upY, f32 upZ);

#endif
