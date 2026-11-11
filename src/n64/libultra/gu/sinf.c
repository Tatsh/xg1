#include "math.h"

enum {
    SINE_EXPONENT_SHIFT = 22,
    SINE_EXPONENT_MASK = 0x1ff,
    SINE_TINY_EXPONENT = 0xe6,
    SINE_SMALL_EXPONENT = 0xff,
    SINE_FINITE_EXPONENT = 0x136,
    SINE_ODD_MULTIPLE_BIT = 1
};

#define SINE_ROUND_NEAREST(value) ((s32)(((value) >= 0.0) ? ((value) + 0.5) : ((value) - 0.5)))

extern const f64 g_adSinfPolynomial[5];
extern const f64 g_dSinfReciprocalPi;
extern const f64 g_dSinfPiHigh;
extern const f64 g_dSinfPiLow;
extern const f32 g_fSinfZero;
extern const f32 __libm_qnan_f;

f32 sinf(f32 angle) {
    f64 value, square, polynomial, multiple, result;
    s32 nearest, bits, exponent;

    bits = *(s32 *)&angle;
    exponent = (bits >> SINE_EXPONENT_SHIFT) & SINE_EXPONENT_MASK;
    if (exponent < SINE_SMALL_EXPONENT) {
        value = angle;
        if (exponent >= SINE_TINY_EXPONENT) {
            square = value * value;
            polynomial = ((g_adSinfPolynomial[4] * square + g_adSinfPolynomial[3]) * square +
                          g_adSinfPolynomial[2]) *
                             square +
                         g_adSinfPolynomial[1];
            result = value + (value * square) * polynomial;
            return (f32)result;
        }
        return angle;
    }

    if (exponent < SINE_FINITE_EXPONENT) {
        value = angle;
        multiple = value * g_dSinfReciprocalPi;
        nearest = SINE_ROUND_NEAREST(multiple);
        multiple = nearest;
        value = value - multiple * g_dSinfPiHigh;
        value = value - multiple * g_dSinfPiLow;
        square = value * value;
        polynomial = ((g_adSinfPolynomial[4] * square + g_adSinfPolynomial[3]) * square +
                      g_adSinfPolynomial[2]) *
                         square +
                     g_adSinfPolynomial[1];
        result = value + (value * square) * polynomial;
        if ((nearest & SINE_ODD_MULTIPLE_BIT) == 0) {
            return (f32)result;
        }
        return -(f32)result;
    }
    if (angle != angle) {
        return __libm_qnan_f;
    }
    return g_fSinfZero;
}
