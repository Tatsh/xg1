#include "gu.h"

void guPerspective(u32 matrix[16],
                   u16 *normalization,
                   f32 fieldOfView,
                   f32 aspect,
                   f32 nearPlane,
                   f32 farPlane,
                   f32 scale) {
    f32 perspective[4][4];

    guPerspectiveF(perspective, normalization, fieldOfView, aspect, nearPlane, farPlane, scale);
    guMtxF2L(perspective, matrix);
}
