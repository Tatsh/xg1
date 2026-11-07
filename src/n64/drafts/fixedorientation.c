#include "n64/drafts/fixedorientation.h"

void BuildFixedOrientationFromDirectionAndUp(
    Mtx *matrix, f32 x, f32 y, f32 z, f32 upX, f32 upY, f32 upZ) {
    Mtx packed;
    f32 right[3];
    f32 up[3];
    f32 direction[3];
    f32 rightLength;
    f32 upLength;
    f32 directionLength;
    u32 *words;
    u32 first;
    u32 second;
    u32 third;

    direction[0] = -x;
    direction[1] = -y;
    direction[2] = -z;
    up[0] = -upX;
    up[1] = -upY;
    up[2] = -upZ;
    if (direction[0] == 0 && direction[1] == 0 && direction[2] == 0) {
        direction[2] = g_flFixedOrientationDirectionFallbackZ;
    }
    if (up[0] == 0 && up[1] == 0 && up[2] == 0) {
        up[1] = g_flFixedOrientationUpFallbackY;
    }
    right[0] = direction[1] * up[2] - direction[2] * up[1];
    right[1] = direction[2] * up[0] - direction[0] * up[2];
    right[2] = direction[0] * up[1] - direction[1] * up[0];
    if (right[0] == 0 && right[1] == 0 && right[2] == 0) {
        right[0] = g_flFixedOrientationCrossFallbackX;
    }
    if (right[0] == 0 && right[1] == 0 && right[2] == 0) {
        up[2] += g_dFixedOrientationUpPerturbation;
        right[0] = direction[1] * up[2] - direction[2] * up[1];
        right[1] = direction[2] * up[0] - direction[0] * up[2];
        right[2] = direction[0] * up[1] - direction[1] * up[0];
        if (right[0] == 0 && right[1] == 0 && right[2] == 0) {
            right[0] = g_flFixedOrientationPerturbedCrossFallbackX;
        }
    }
    up[0] = direction[1] * right[2] - direction[2] * right[1];
    up[1] = direction[2] * right[0] - direction[0] * right[2];
    up[2] = direction[0] * right[1] - direction[1] * right[0];
    if (up[0] == 0 && up[1] == 0 && up[2] == 0) {
        up[0] = g_flFixedOrientationRecomputedUpFallbackX;
    }
    rightLength = __builtin_sqrtf(right[0] * right[0] + right[1] * right[1] + right[2] * right[2]);
    upLength = __builtin_sqrtf(up[0] * up[0] + up[1] * up[1] + up[2] * up[2]);
    directionLength = __builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                                      direction[2] * direction[2]);
    right[0] /= rightLength;
    right[1] /= rightLength;
    right[2] /= rightLength;
    up[0] /= upLength;
    up[1] /= upLength;
    up[2] /= upLength;
    direction[0] /= directionLength;
    direction[1] /= directionLength;
    direction[2] /= directionLength;

    words = (u32 *)&packed;
    words[6] = 0;
    words[7] = 1;
    words[14] = 0;
    first = (s32)(right[0] * g_flFixedOrientationFixedScale);
    second = (s32)(right[1] * g_flFixedOrientationFixedScale);
    third = (s32)(right[2] * g_flFixedOrientationFixedScale);
    words[0] = (first & GU_MTX_INTEGER_MASK) | (second >> GU_MTX_FRACTION_BITS);
    words[1] = third & GU_MTX_INTEGER_MASK;
    words[8] = (first << GU_MTX_FRACTION_BITS) | (second & GU_MTX_FRACTION_MASK);
    words[9] = third << GU_MTX_FRACTION_BITS;
    first = (s32)(up[0] * g_flFixedOrientationFixedScale);
    second = (s32)(up[1] * g_flFixedOrientationFixedScale);
    third = (s32)(up[2] * g_flFixedOrientationFixedScale);
    words[2] = (first & GU_MTX_INTEGER_MASK) | (second >> GU_MTX_FRACTION_BITS);
    words[3] = third & GU_MTX_INTEGER_MASK;
    words[10] = (first << GU_MTX_FRACTION_BITS) | (second & GU_MTX_FRACTION_MASK);
    words[11] = third << GU_MTX_FRACTION_BITS;
    first = (s32)(direction[0] * g_flFixedOrientationFixedScale);
    second = (s32)(direction[1] * g_flFixedOrientationFixedScale);
    third = (s32)(direction[2] * g_flFixedOrientationFixedScale);
    words[4] = (first & GU_MTX_INTEGER_MASK) | (second >> GU_MTX_FRACTION_BITS);
    words[5] = third & GU_MTX_INTEGER_MASK;
    words[12] = (first << GU_MTX_FRACTION_BITS) | (second & GU_MTX_FRACTION_MASK);
    words[13] = third << GU_MTX_FRACTION_BITS;
    words[15] = 0;
    *matrix = packed;
}
