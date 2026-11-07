#include "common/libultra/include/gu.h"

void guMtxXFMF(f32 matrix[4][4], f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ) {
    *outX = matrix[0][0] * x + matrix[1][0] * y + matrix[2][0] * z + matrix[3][0];
    *outY = matrix[0][1] * x + matrix[1][1] * y + matrix[2][1] * z + matrix[3][1];
    *outZ = matrix[0][2] * x + matrix[1][2] * y + matrix[2][2] * z + matrix[3][2];
}
