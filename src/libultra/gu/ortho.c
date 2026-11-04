#include "gu.h"

void guOrtho(u32 matrix[16],
             f32 left,
             f32 right,
             f32 bottom,
             f32 top,
             f32 nearPlane,
             f32 farPlane,
             f32 scale) {
    f32 projection[4][4];

    guOrthoF(projection, left, right, bottom, top, nearPlane, farPlane, scale);
    guMtxF2L(projection, matrix);
}
