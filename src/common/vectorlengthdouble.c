#include "common/vector.h"

f64 CalculateDoubleVectorLengthWithFloatSqrt(f64 x, f64 y, f64 z) {
    return __builtin_sqrtf(x * x + y * y + z * z);
}
