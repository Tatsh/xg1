#include "gu.h"

void guRotate(u32 matrix[16], f32 angle, f32 x, f32 y, f32 z) {
    f32 rotation[4][4];

    guRotateF(rotation, angle, x, y, z);
    guMtxF2L(rotation, matrix);
}
