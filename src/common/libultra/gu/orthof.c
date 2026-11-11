#include "common/libultra/include/gu.h"

void guOrthoF(f32 matrix[4][4],
              f32 left,
              f32 right,
              f32 bottom,
              f32 top,
              f32 nearPlane,
              f32 farPlane,
              f32 scale) {
    s32 row;
    s32 column;

    guMtxIdentF(matrix);
    matrix[0][0] = 2.0f / (right - left);
    matrix[1][1] = 2.0f / (top - bottom);
    matrix[2][2] = -2.0f / (farPlane - nearPlane);
    matrix[3][0] = -(right + left) / (right - left);
    matrix[3][1] = -(top + bottom) / (top - bottom);
    matrix[3][2] = -(farPlane + nearPlane) / (farPlane - nearPlane);
    matrix[3][3] = 1.0f;

    for (row = 0; row < 4; row++) {
        for (column = 0; column < 4; column++) {
            matrix[row][column] *= scale;
        }
    }
}
