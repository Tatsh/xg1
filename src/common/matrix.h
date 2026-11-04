#ifndef XG1_MATRIX_H
#define XG1_MATRIX_H

#include "gu.h"

/** @ghidraAddress USA: 0x80054b64 */
void CopyMatrixWithAddedTranslation(f32 source[4][4], f32 destination[4][4], f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x800554b8 */
void TransformPointByAffineMatrix(f32 matrix[4][4], f32 point[3], f32 output[3]);

/** @ghidraAddress USA: 0x80055854 */
void UnpackRspFixedMatrixToFloat(const u32 source[16], f32 destination[4][4]);

#endif
