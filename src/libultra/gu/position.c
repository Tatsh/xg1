#include "gu.h"

void guPosition(u32 matrix[16], f32 roll, f32 pitch, f32 yaw, f32 scale, f32 x, f32 y, f32 z) {
    f32 transformation[4][4];

    guPositionF(transformation, roll, pitch, yaw, scale, x, y, z);
    guMtxF2L(transformation, matrix);
}
