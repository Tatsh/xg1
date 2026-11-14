#include "gu.h"

void guMtxL2F(f32 destination[4][4], const u32 source[16]) {
    s32 row;
    s32 pair;
    u32 firstFixed;
    u32 secondFixed;
    s32 firstSigned;
    s32 secondSigned;
    const u32 *integer = source;
    const u32 *fraction = source + GU_MTX_HALF_WORDS;

    for (row = 0; row < 4; row++) {
        for (pair = 0; pair < 2; pair++) {
            firstFixed = (*integer & GU_MTX_INTEGER_MASK) |
                         ((*fraction >> GU_MTX_FRACTION_BITS) & GU_MTX_FRACTION_MASK);
            secondFixed = ((*integer++ << GU_MTX_FRACTION_BITS) & GU_MTX_INTEGER_MASK) |
                          (*fraction++ & GU_MTX_FRACTION_MASK);
            firstSigned = *(s32 *)&firstFixed;
            secondSigned = *(s32 *)&secondFixed;
            destination[row][pair * 2] = (f32)firstSigned / (f32)(1U << GU_MTX_FRACTION_BITS);
            destination[row][pair * 2 + 1] = (f32)secondSigned / (f32)(1U << GU_MTX_FRACTION_BITS);
        }
    }
}
