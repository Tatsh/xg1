#include "gu.h"

void guRotateRPY(u32 matrix[16], f32 roll, f32 pitch, f32 yaw) {
    f32 rotation[4][4];

    guRotateRPYF(rotation, roll, pitch, yaw);
    guMtxF2L(rotation, matrix);
}
