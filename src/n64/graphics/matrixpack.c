#include "n64/graphics/matrix.h"

void PackFloatMatrixToRspFixed(f32 source[4][4], Mtx *destination) {
    u32 *words = (u32 *)destination;
    u32 first;
    u32 second;
    u32 third;
    u32 fourth;

    first = (s32)(source[0][0] * g_flMatrixFloatToFixedScale);
    second = (s32)(source[0][1] * g_flMatrixFloatToFixedScale);
    third = (s32)(source[0][2] * g_flMatrixFloatToFixedScale);
    fourth = (s32)(source[0][3] * g_flMatrixFloatToFixedScale);
    words[0] = (first & GU_MTX_INTEGER_MASK) | (second >> GU_MTX_FRACTION_BITS);
    words[1] = (third & GU_MTX_INTEGER_MASK) | (fourth >> GU_MTX_FRACTION_BITS);
    words[GU_MTX_HALF_WORDS] = (first << GU_MTX_FRACTION_BITS) | (second & GU_MTX_FRACTION_MASK);
    words[GU_MTX_HALF_WORDS + 1] =
        (third << GU_MTX_FRACTION_BITS) | (fourth & GU_MTX_FRACTION_MASK);

    first = (s32)(source[1][0] * g_flMatrixFloatToFixedScale);
    second = (s32)(source[1][1] * g_flMatrixFloatToFixedScale);
    third = (s32)(source[1][2] * g_flMatrixFloatToFixedScale);
    fourth = (s32)(source[1][3] * g_flMatrixFloatToFixedScale);
    words[2] = (first & GU_MTX_INTEGER_MASK) | (second >> GU_MTX_FRACTION_BITS);
    words[3] = (third & GU_MTX_INTEGER_MASK) | (fourth >> GU_MTX_FRACTION_BITS);
    words[GU_MTX_HALF_WORDS + 2] =
        (first << GU_MTX_FRACTION_BITS) | (second & GU_MTX_FRACTION_MASK);
    words[GU_MTX_HALF_WORDS + 3] =
        (third << GU_MTX_FRACTION_BITS) | (fourth & GU_MTX_FRACTION_MASK);

    first = (s32)(source[2][0] * g_flMatrixFloatToFixedScale);
    second = (s32)(source[2][1] * g_flMatrixFloatToFixedScale);
    third = (s32)(source[2][2] * g_flMatrixFloatToFixedScale);
    fourth = (s32)(source[2][3] * g_flMatrixFloatToFixedScale);
    words[4] = (first & GU_MTX_INTEGER_MASK) | (second >> GU_MTX_FRACTION_BITS);
    words[5] = (third & GU_MTX_INTEGER_MASK) | (fourth >> GU_MTX_FRACTION_BITS);
    words[GU_MTX_HALF_WORDS + 4] =
        (first << GU_MTX_FRACTION_BITS) | (second & GU_MTX_FRACTION_MASK);
    words[GU_MTX_HALF_WORDS + 5] =
        (third << GU_MTX_FRACTION_BITS) | (fourth & GU_MTX_FRACTION_MASK);

    first = (s32)(source[3][0] * g_flMatrixFloatToFixedScale);
    second = (s32)(source[3][1] * g_flMatrixFloatToFixedScale);
    third = (s32)(source[3][2] * g_flMatrixFloatToFixedScale);
    fourth = (s32)(source[3][3] * g_flMatrixFloatToFixedScale);
    words[6] = (first & GU_MTX_INTEGER_MASK) | (second >> GU_MTX_FRACTION_BITS);
    words[7] = (third & GU_MTX_INTEGER_MASK) | (fourth >> GU_MTX_FRACTION_BITS);
    words[GU_MTX_HALF_WORDS + 6] =
        (first << GU_MTX_FRACTION_BITS) | (second & GU_MTX_FRACTION_MASK);
    words[GU_MTX_HALF_WORDS + 7] =
        (third << GU_MTX_FRACTION_BITS) | (fourth & GU_MTX_FRACTION_MASK);
}
