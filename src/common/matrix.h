#ifndef XG1_MATRIX_H
#define XG1_MATRIX_H

#include "gu.h"

/** @ghidraAddress USA: 0x80055854 */
void UnpackRspFixedMatrixToFloat(const u32 source[16], f32 destination[4][4]);

#endif
