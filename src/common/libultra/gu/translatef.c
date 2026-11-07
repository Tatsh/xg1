#include "common/libultra/include/gu.h"

void guTranslateF(f32 matrix[4][4], f32 x, f32 y, f32 z) {
    guMtxIdentF(matrix);
    matrix[3][0] = x;
    matrix[3][1] = y;
    matrix[3][2] = z;
}
