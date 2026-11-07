#include "gu.h"

void guScale(u32 matrix[16], f32 x, f32 y, f32 z) {
    f32 scale[4][4];

    guScaleF(scale, x, y, z);
    guMtxF2L(scale, matrix);
}
