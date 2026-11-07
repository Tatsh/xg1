#include "common/libultra/include/gu.h"

void guScaleF(f32 matrix[4][4], f32 x, f32 y, f32 z) {
    guMtxIdentF(matrix);
    matrix[0][0] = x;
    matrix[1][1] = y;
    matrix[2][2] = z;
    matrix[3][3] = 1.0f;
}
