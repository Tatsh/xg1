#include "n64/track/fixedorientation.h"

void BuildFixedOrientationFromDirectionAndUp(
    Mtx *matrix, f32 x, f32 y, f32 z, f32 upX, f32 upY, f32 upZ) {
    /* The original stack frame reserves 64 bytes before the three basis vectors. */
    Mtx unused;
    f32 right[3];
    f32 up[3];
    f32 direction[3];
    f32 rightLength;
    f32 upLength;
    f32 directionLength;
    u32 *words = (u32 *)matrix;
    f32 rightX;
    f32 rightY;
    f32 rightZ;
    f32 unitUpX;
    f32 unitUpY;
    f32 unitUpZ;
    f32 directionX;
    f32 directionY;
    f32 directionZ;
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

    rightX = right[0] / rightLength;
    rightY = right[1] / rightLength;
    rightZ = right[2] / rightLength;
    unitUpX = up[0] / upLength;
    unitUpY = up[1] / upLength;
    unitUpZ = up[2] / upLength;
    directionX = direction[0] / directionLength;
    directionY = direction[1] / directionLength;
    directionZ = direction[2] / directionLength;

    words[6] = 0;
    words[7] = 1;
    words[14] = 0;

    /* Preserve the original vector stores after the homogeneous row is initialised. */
    right[0] = rightX;
    right[1] = rightY;
    right[2] = rightZ;
    up[0] = unitUpX;
    up[1] = unitUpY;
    up[2] = unitUpZ;
    direction[0] = directionX;
    direction[1] = directionY;
    direction[2] = directionZ;

    first = (s32)(rightX * g_flFixedOrientationFixedScale);
    second = (s32)(rightY * g_flFixedOrientationFixedScale);
    third = (s32)(rightZ * g_flFixedOrientationFixedScale);
    words[0] = (first & GU_MTX_INTEGER_MASK) | (second >> GU_MTX_FRACTION_BITS);
    words[1] = third & GU_MTX_INTEGER_MASK;
    words[8] = (first << GU_MTX_FRACTION_BITS) | (second & GU_MTX_FRACTION_MASK);
    words[9] = third << GU_MTX_FRACTION_BITS;
    first = (s32)(unitUpX * g_flFixedOrientationFixedScale);
    second = (s32)(unitUpY * g_flFixedOrientationFixedScale);
    third = (s32)(unitUpZ * g_flFixedOrientationFixedScale);
    words[2] = (first & GU_MTX_INTEGER_MASK) | (second >> GU_MTX_FRACTION_BITS);
    words[3] = third & GU_MTX_INTEGER_MASK;
    words[10] = (first << GU_MTX_FRACTION_BITS) | (second & GU_MTX_FRACTION_MASK);
    words[11] = third << GU_MTX_FRACTION_BITS;
    first = (s32)(directionX * g_flFixedOrientationFixedScale);
    second = (s32)(directionY * g_flFixedOrientationFixedScale);
    third = (s32)(directionZ * g_flFixedOrientationFixedScale);
    words[4] = (first & GU_MTX_INTEGER_MASK) | (second >> GU_MTX_FRACTION_BITS);
    words[5] = third & GU_MTX_INTEGER_MASK;
    words[12] = (first << GU_MTX_FRACTION_BITS) | (second & GU_MTX_FRACTION_MASK);
    words[13] = third << GU_MTX_FRACTION_BITS;
    words[15] = 0;
}
