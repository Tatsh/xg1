#ifndef XG1_COMMON_MATRIX_H
#define XG1_COMMON_MATRIX_H

#include "ultratypes.h"

/** Reciprocal of 180, rounded to single precision before Euler degree conversion.
 * @ghidraAddress USA: 0x8004bc4c
 */
extern const f32 g_flEulerRotationReciprocalHalfTurn;
/** Negative pi, rounded to double precision from -3.1415926536.
 * @ghidraAddress USA: 0x8004bc50
 */
extern const f64 g_dEulerRotationNegativePi;
/** Unit diagonal value for the Euler rotation's unchanged axes and homogeneous element.
 * @ghidraAddress USA: 0x8004bc58
 */
extern const f32 g_flEulerRotationIdentity;

/** Build clockwise axis rotations and compose the row-stored product X * (Y * Z).
 * Each angle is multiplied by the single-precision reciprocal of 180, then by double-precision
 * negative pi, and narrowed to single precision before sine and cosine evaluation. Construct
 * Z directly in the output, then multiply Y and X into the output in two separate operations.
 * Translation elements are positive zero and the homogeneous diagonal element is one.
 * @param matrix Writable, float-aligned storage for sixteen elements.
 * @param x X rotation in degrees.
 * @param y Y rotation in degrees.
 * @param z Z rotation in degrees.
 * @pre Angles and intermediate arithmetic are finite and within the trigonometric routines'
 * supported range. Output storage is accessible throughout both matrix multiplications.
 * @ghidraAddress USA: 0x8005493c
 */
void BuildClockwiseEulerZYXRotationMatrix(f32 matrix[4][4], f32 x, f32 y, f32 z);

/**
 * Multiply two matrices, preserving either input when the destination equals its base.
 * @param first Readable sixteen-element left factor.
 * @param second Readable sixteen-element right factor.
 * @param result Writable sixteen-element product. Exact equality with either input is supported.
 * @pre Partial overlaps are excluded; only equal base addresses activate temporary storage.
 * @ghidraAddress USA: 0x80054c54
 */
void MultiplyMatrices4x4AliasSafe(f32 first[4][4], f32 second[4][4], f32 result[4][4]);

#endif
