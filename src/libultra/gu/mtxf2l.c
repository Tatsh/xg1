#include "gu.h"

void guMtxF2L(const f32 source[4][4], u32 destination[16]) {
    s32 row, pair;
    s32 first, second;
    u32 *integer = destination;
    u32 *fraction = destination + GU_MTX_HALF_WORDS;

    for (row = 0; row < 4; row++) {
        for (pair = 0; pair < 2; pair++) {
            first = FTOFIX32(source[row][pair * 2]);
            second = FTOFIX32(source[row][pair * 2 + 1]);
            *integer++ = (first & GU_MTX_INTEGER_MASK) |
                         ((second >> GU_MTX_FRACTION_BITS) & GU_MTX_FRACTION_MASK);
            *fraction++ = (((u32)first << GU_MTX_FRACTION_BITS) & GU_MTX_INTEGER_MASK) |
                          (second & GU_MTX_FRACTION_MASK);
        }
    }
}
