#include "n64/libultra/include/mantissa_exponent.h"

f64 ExtractDoubleMantissaExponent(f64 value, s32 *exponent) {
    f64 magnitude;

    *exponent = 0;
    if (value == 0.0) {
        return value;
    }

    magnitude = value > 0.0 ? value : -value;
    if (magnitude >= 1.0) {
        do {
            magnitude *= 0.5;
            ++*exponent;
        } while (magnitude >= 1.0);
    }
    while (magnitude < 0.5) {
        magnitude *= 2.0;
        --*exponent;
    }
    return value > 0.0 ? magnitude : -magnitude;
}

f64 ScaleDoubleByIntegerPowerOfTwo(f64 value, s32 exponent) {
    if (exponent != 0) {
        value *= (f64)(1 << exponent);
    }
    return value;
}
