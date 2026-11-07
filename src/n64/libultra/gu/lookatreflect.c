#include "gu.h"

void guLookAtReflect(Mtx *matrix,
                     LookAt *reflection,
                     f32 eyeX,
                     f32 eyeY,
                     f32 eyeZ,
                     f32 targetX,
                     f32 targetY,
                     f32 targetZ,
                     f32 upX,
                     f32 upY,
                     f32 upZ) {
    f32 view[4][4];

    guLookAtReflectF(view, reflection, eyeX, eyeY, eyeZ, targetX, targetY, targetZ, upX, upY, upZ);
    guMtxF2L(view, (u32 *)matrix);
}
