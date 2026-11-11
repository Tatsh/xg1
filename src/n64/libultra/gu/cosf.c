#include "math.h"

enum {
    COSINE_EXPONENT_SHIFT = 22,
    COSINE_EXPONENT_MASK = 0x1ff,
    COSINE_FINITE_EXPONENT = 0x136,
    COSINE_ODD_MULTIPLE_BIT = 1
};

#define COSINE_HALF 0.5
#define COSINE_ROUND_NEAREST(value)                                                                \
    ((s32)(((value) >= 0.0) ? ((value) + COSINE_HALF) : ((value) - COSINE_HALF)))

extern const f64 g_adCosfPolynomial[5];
extern const f64 g_dCosfReciprocalPi;
extern const f64 g_dCosfPiHigh;
extern const f64 g_dCosfPiLow;
extern const f32 g_flCosfZero;
extern const f32 __libm_qnan_f;

f32 cosf(f32 angle) {
    f64 value, square, polynomial, multiple, result;
    f32 magnitude;
    s32 nearest, bits, exponent;

    bits = *(s32 *)&angle;
    exponent = (bits >> COSINE_EXPONENT_SHIFT) & COSINE_EXPONENT_MASK;
    if (exponent < COSINE_FINITE_EXPONENT) {
        magnitude = angle > 0.0f ? angle : -angle;
        value = magnitude;
        multiple = value * g_dCosfReciprocalPi + COSINE_HALF;
        nearest = COSINE_ROUND_NEAREST(multiple);
        multiple = nearest;
        multiple -= COSINE_HALF;
        value = value - multiple * g_dCosfPiHigh;
        value = value - multiple * g_dCosfPiLow;
        square = value * value;
        polynomial = ((g_adCosfPolynomial[4] * square + g_adCosfPolynomial[3]) * square +
                      g_adCosfPolynomial[2]) *
                         square +
                     g_adCosfPolynomial[1];
        result = value + (value * square) * polynomial;
        if ((nearest & COSINE_ODD_MULTIPLE_BIT) == 0) {
            return (f32)result;
        }
        return -(f32)result;
    }
    if (angle != angle) {
        return __libm_qnan_f;
    }
    return g_flCosfZero;
}
