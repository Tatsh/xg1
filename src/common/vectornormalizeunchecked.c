#include "vector.h"

void NormalizeVectorComponentsUnchecked(f32 *x, f32 *y, f32 *z) {
    f32 length;

    length = __builtin_sqrtf(*x * *x + *y * *y + *z * *z);
    *x /= length;
    *y /= length;
    *z /= length;
}
