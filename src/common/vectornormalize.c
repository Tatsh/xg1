#include "common/vector.h"

void NormalizeVectorComponentsOrZero(f32 *x, f32 *y, f32 *z) {
    f32 length;

    length = __builtin_sqrtf(*x * *x + *y * *y + *z * *z);
    if ((f64)length >= g_dVectorMinimumNormalizableLength) {
        *x /= length;
        *y /= length;
        *z /= length;
    } else {
        *x = *y = *z = 0.0f;
    }
}
