#ifndef XG1_MATRIX_H
#define XG1_MATRIX_H

#include "gu.h"

/** Build an X-axis rotation with no translation or scale.
 * @param matrix Writable storage for sixteen floating-point elements.
 * @param angle Rotation angle in degrees, converted using the negative-pi convention.
 * @ghidraAddress USA: 0x8005472c
 */
void BuildXRotationMatrixDegrees(f32 matrix[4][4], f32 angle);

/** Build a Y-axis rotation with no translation or scale.
 * @param matrix Writable storage for sixteen floating-point elements.
 * @param angle Rotation angle in degrees, converted using the negative-pi convention.
 * @ghidraAddress USA: 0x800547dc
 */
void BuildYRotationMatrixDegrees(f32 matrix[4][4], f32 angle);

/** Build a Z-axis rotation with no translation or scale.
 * @param matrix Writable storage for sixteen floating-point elements.
 * @param angle Rotation angle in degrees, converted using the negative-pi convention.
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

/** Scale of 65536 used before truncating floating-point matrix elements to signed 16.16.
 * @ghidraAddress USA: 0x8004bc74
 */
extern const f32 g_flMatrixFloatToFixedScale;

/** Copy a matrix and add to its three translation elements.
 * @param source Readable sixteen-element matrix.
 * @param destination Writable sixteen-element matrix; may equal source.
 * @param x Translation added to element [3][0].
 * @param y Translation added to element [3][1].
 * @param z Translation added to element [3][2].
 * @ghidraAddress USA: 0x80054b64
 */
void CopyMatrixWithAddedTranslation(f32 source[4][4], f32 destination[4][4], f32 x, f32 y, f32 z);

/** Build an identity matrix with the supplied translation in its final row.
 * @param matrix Writable storage for sixteen floating-point elements.
 * @param x X translation in world units.
 * @param y Y translation in world units.
 * @param z Z translation in world units.
 * @ghidraAddress USA: 0x80054b18
 */
void BuildTranslationMatrixF(f32 matrix[4][4], f32 x, f32 y, f32 z);

/** Build a diagonal scale matrix with a unit homogeneous element.
 * @param matrix Writable storage for sixteen floating-point elements.
 * @param x X scale factor.
 * @param y Y scale factor.
 * @param z Z scale factor.
 * @ghidraAddress USA: 0x80054c08
 */
void BuildScaleMatrix4x4(f32 matrix[4][4], f32 x, f32 y, f32 z);

/**
 * Multiply two matrices, preserving either input when the destination equals its base.
 * @param first Readable sixteen-element left factor.
 * @param second Readable sixteen-element right factor.
 * @param result Writable sixteen-element product. Exact equality with either input is supported.
 * @pre Partial overlaps are excluded; only equal base addresses activate temporary storage.
 * @ghidraAddress USA: 0x80054c54
 */
void MultiplyMatrices4x4AliasSafe(f32 first[4][4], f32 second[4][4], f32 result[4][4]);

/** Transform a point through a matrix's first three columns and final translation row.
 * @param matrix Readable affine matrix, with sixteen floating-point elements.
 * @param point Readable three-element point in source coordinates.
 * @param output Writable three-element transformed point.
 * @pre Output storage does not overlap the input point or matrix. Input elements are reread
 * after each output component is written.
 * @ghidraAddress USA: 0x800554b8
 */
void TransformPointByAffineMatrix(f32 matrix[4][4], f32 point[3], f32 output[3]);

/** Convert floating-point elements to the split RSP signed 16.16 representation.
 * @param source Readable sixteen-element matrix, with values representable in signed 16.16.
 * @param destination Writable 64-byte matrix. Conversion truncates towards zero.
 * @pre Source and destination storage do not overlap.
 * @ghidraAddress USA: 0x80055644
 */
void PackFloatMatrixToRspFixed(f32 source[4][4], Mtx *destination);

/** Convert a split RSP signed 16.16 matrix to floating-point elements.
 * @param source Readable sixteen-word matrix, with integer halves before fractional halves.
 * @param destination Writable sixteen-element floating-point matrix.
 * @pre Source and destination storage do not overlap.
 * @ghidraAddress USA: 0x80055854
 */
void UnpackRspFixedMatrixToFloat(const u32 source[16], f32 destination[4][4]);

/** Build a floating-point direction/up orientation with zero translation.
 * Both vectors are negated. Zero direction substitutes positive Z, zero up substitutes positive Y,
 * and zero cross products substitute positive X. Recomputed up is direction crossed with right.
 * Each basis row is normalised separately. Degenerate input can produce repeated basis axes.
 * @param matrix Writable storage for sixteen floating-point elements.
 * @param directionX Direction X component.
 * @param directionY Direction Y component.
 * @param directionZ Direction Z component.
 * @param upX Up-vector X component.
 * @param upY Up-vector Y component.
 * @param upZ Up-vector Z component.
 * @pre Input and intermediate values are finite; squared lengths after fallback neither
 * overflow nor underflow to zero.
 * @ghidraAddress USA: 0x800560bc
 */
void BuildDirectionUpOrientationMatrixF(
    f32 matrix[4][4], f32 directionX, f32 directionY, f32 directionZ, f32 upX, f32 upY, f32 upZ);

/** Build a normalised direction/up basis and pack the basis as an RSP matrix.
 * Both input vectors are negated. An exactly zero direction receives positive Z, and an exactly
 * zero up vector receives positive Y. Their cross product supplies the first basis row, with
 * positive X substituted when zero. The second row is direction crossed with the first row,
 * also with positive X substituted when zero. Each row is normalised independently. Degenerate
 * inputs can therefore produce repeated axes. Translation is zero and the homogeneous element
 * is one. The original second cross-product degeneracy check remains in the implementation.
 * @param matrix Writable, aligned 64-byte output matrix in split signed 16.16 representation.
 * @param x Direction X component.
 * @param y Direction Y component.
 * @param z Direction Z component.
 * @param upX Up-vector X component.
 * @param upY Up-vector Y component.
 * @param upZ Up-vector Z component.
 * @pre Components and intermediate arithmetic are finite; squared vector lengths do not
 * underflow to zero after fallback or overflow. Converted basis elements fit signed 16.16.
 * @ghidraAddress USA: 0x80055be8
 */
void BuildFixedOrientationFromDirectionAndUp(
    Mtx *matrix, f32 x, f32 y, f32 z, f32 upX, f32 upY, f32 upZ);

#endif
