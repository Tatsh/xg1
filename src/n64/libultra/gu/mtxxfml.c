#include "gu.h"

void guMtxXFML(const u32 matrix[16], f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ) {
    f32 floating[4][4];

    guMtxL2F(floating, matrix);
    guMtxXFMF(floating, x, y, z, outX, outY, outZ);
}
