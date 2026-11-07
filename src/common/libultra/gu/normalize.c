#include "common/libultra/include/gu.h"

void guNormalize(f32 *x, f32 *y, f32 *z) {
    f32 inverseLength;

    inverseLength = 1.0f / sqrtf(*x * *x + *y * *y + *z * *z);
    *x *= inverseLength;
    *y *= inverseLength;
    *z *= inverseLength;
}
