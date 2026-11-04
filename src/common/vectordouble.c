#include "vector.h"

void NormalizeVectorComponentsWithForwardFallback(f64 *x, f64 *y, f64 *z) {
    f64 length;

    length = __builtin_sqrtf(*x * *x + *y * *y + *z * *z);
    if (length > g_dVectorNormalizationMinimumLength) {
        length = g_dVectorNormalizationUnit / length;
        *x *= length;
        *y *= length;
        *z *= length;
    } else {
        *x = 0.0;
        *y = 0.0;
        *z = g_dVectorForwardFallbackZ;
    }
}
