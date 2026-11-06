#ifndef XG1_MATRIX_H
#define XG1_MATRIX_H

#include "gu.h"

/** @ghidraAddress USA: 0x8005472c */
void BuildXRotationMatrixDegrees(f32 matrix[4][4], f32 angle);

/** @ghidraAddress USA: 0x800547dc */
void BuildYRotationMatrixDegrees(f32 matrix[4][4], f32 angle);

/** @ghidraAddress USA: 0x8005488c */
void BuildZRotationMatrixDegrees(f32 matrix[4][4], f32 angle);

/** @ghidraAddress USA: 0x8004bc18 */
extern const f32 g_flXRotationReciprocalHalfTurn;
/** @ghidraAddress USA: 0x8004bc20 */
extern const f64 g_dXRotationNegativePi;
/** @ghidraAddress USA: 0x8004bc28 */
extern const f32 g_flXRotationIdentity;
/** @ghidraAddress USA: 0x8004bc2c */
extern const f32 g_flYRotationReciprocalHalfTurn;
/** @ghidraAddress USA: 0x8004bc30 */
extern const f64 g_dYRotationNegativePi;
/** @ghidraAddress USA: 0x8004bc38 */
extern const f32 g_flYRotationIdentity;
/** @ghidraAddress USA: 0x8004bc3c */
extern const f32 g_flZRotationReciprocalHalfTurn;
/** @ghidraAddress USA: 0x8004bc40 */
extern const f64 g_dZRotationNegativePi;
/** @ghidraAddress USA: 0x8004bc48 */
extern const f32 g_flZRotationIdentity;

/** @ghidraAddress USA: 0x8004bc74 */
extern const f32 g_flMatrixFloatToFixedScale;

/** @ghidraAddress USA: 0x80054b64 */
void CopyMatrixWithAddedTranslation(f32 source[4][4], f32 destination[4][4], f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x80054b18 */
void BuildTranslationMatrixF(f32 matrix[4][4], f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x80054c08 */
void BuildScaleMatrix4x4(f32 matrix[4][4], f32 x, f32 y, f32 z);

/**
 * The destination may equal either input. Other overlaps retain direct writes.
 * @ghidraAddress USA: 0x80054c54
 */
void MultiplyMatrices4x4AliasSafe(f32 first[4][4], f32 second[4][4], f32 result[4][4]);

/** @ghidraAddress USA: 0x800554b8 */
void TransformPointByAffineMatrix(f32 matrix[4][4], f32 point[3], f32 output[3]);

/** @ghidraAddress USA: 0x80055644 */
void PackFloatMatrixToRspFixed(f32 source[4][4], Mtx *destination);

/** @ghidraAddress USA: 0x80055854 */
void UnpackRspFixedMatrixToFloat(const u32 source[16], f32 destination[4][4]);

/** @ghidraAddress USA: 0x80055be8 */
void BuildFixedOrientationFromDirectionAndUp(
    Mtx *matrix, f32 x, f32 y, f32 z, f32 upX, f32 upY, f32 upZ);

#endif
