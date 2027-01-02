#ifndef XG1_COMMON_MATRIX_H
#define XG1_COMMON_MATRIX_H

/**
 * @file
 * Affine point transformation, single-axis rotation matrices in degrees, and their constants.
 */

#include "ultratypes.h"

/** Transform a point through a matrix's first three columns and final translation row.
 * Write X, then Y, then Z, rereading input elements after each store. Overlapping output changes
 * later input reads; an in-place call therefore does not capture the original point first.
 * @param matrix Readable affine matrix, with sixteen floating-point elements.
 * @param point Readable three-element point in source coordinates.
 * @param output Writable three-element transformed point.
 * @pre All referenced input and output elements remain accessible throughout the ordered writes.
 * @ghidraAddress USA: 0x800554b8
 */
void TransformPointByAffineMatrix(f32 matrix[4][4], f32 point[3], f32 output[3]);

/** Build an X-axis rotation with no translation or scale.
 * @param matrix Writable, float-aligned storage for sixteen floating-point elements.
 * @param angle Rotation angle in degrees, converted using the negative-pi convention.
 * @pre Angle and intermediate arithmetic are finite and within the trigonometric routines'
 * supported range. Degree scaling rounds to float before multiplication by double negative pi.
 * @ghidraAddress USA: 0x8005472c
 */
void BuildXRotationMatrixDegrees(f32 matrix[4][4], f32 angle);

/** Build a Y-axis rotation with no translation or scale.
 * @param matrix Writable, float-aligned storage for sixteen floating-point elements.
 * @param angle Rotation angle in degrees, converted using the negative-pi convention.
 * @pre Angle and intermediate arithmetic are finite and within the trigonometric routines'
 * supported range. Degree scaling rounds to float before multiplication by double negative pi.
 * @ghidraAddress USA: 0x800547dc
 */
void BuildYRotationMatrixDegrees(f32 matrix[4][4], f32 angle);

/** Build a Z-axis rotation with no translation or scale.
 * @param matrix Writable, float-aligned storage for sixteen floating-point elements.
 * @param angle Rotation angle in degrees, converted using the negative-pi convention.
 * @pre Angle and intermediate arithmetic are finite and within the trigonometric routines'
 * supported range. Degree scaling rounds to float before multiplication by double negative pi.
 * @ghidraAddress USA: 0x8005488c
 */
void BuildZRotationMatrixDegrees(f32 matrix[4][4], f32 angle);

/** Reciprocal of 180 used in X rotation degree conversion.
 * @ghidraAddress USA: 0x8004bc18
 */
extern const f32 g_flXRotationReciprocalHalfTurn;
/** Negative pi used after the single-precision X rotation degree scaling.
 * @ghidraAddress USA: 0x8004bc20
 */
extern const f64 g_dXRotationNegativePi;
/** Unit value for the X rotation's unchanged axis and homogeneous element.
 * @ghidraAddress USA: 0x8004bc28
 */
extern const f32 g_flXRotationIdentity;
/** Reciprocal of 180 used in Y rotation degree conversion.
 * @ghidraAddress USA: 0x8004bc2c
 */
extern const f32 g_flYRotationReciprocalHalfTurn;
/** Negative pi used after the single-precision Y rotation degree scaling.
 * @ghidraAddress USA: 0x8004bc30
 */
extern const f64 g_dYRotationNegativePi;
/** Unit value for the Y rotation's unchanged axis and homogeneous element.
 * @ghidraAddress USA: 0x8004bc38
 */
extern const f32 g_flYRotationIdentity;
/** Reciprocal of 180 used in Z rotation degree conversion.
 * @ghidraAddress USA: 0x8004bc3c
 */
extern const f32 g_flZRotationReciprocalHalfTurn;
/** Negative pi used after the single-precision Z rotation degree scaling.
 * @ghidraAddress USA: 0x8004bc40
 */
extern const f64 g_dZRotationNegativePi;
/** Unit value for the Z rotation's unchanged axis and homogeneous element.
 * @ghidraAddress USA: 0x8004bc48
 */
extern const f32 g_flZRotationIdentity;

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
