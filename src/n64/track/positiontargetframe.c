#include "n64/track/positiontargetframe.h"

void BuildFixedFrameFromPositionTargetAndUp(Mtx *matrix,
                                            f32 x,
                                            f32 y,
                                            f32 z,
                                            f32 targetX,
                                            f32 targetY,
                                            f32 targetZ,
                                            f32 upX,
                                            f32 upY,
                                            f32 upZ) {
    /* The original frame reserves 64 unused bytes before the basis vectors. */
    Mtx unused;
    f32 right[3];
    f32 up[3];
    f32 direction[3];
    Mtx translation;
    Mtx orientation;
    f32 rightLength, upLength, directionLength;
    u32 *words;
    u32 first, second, third;

    guTranslate(&translation, x, y, z);
    direction[0] = targetX - x;
    direction[1] = targetY - y;
    direction[2] = z - targetZ;
    up[0] = upX;
    up[1] = upY;
    up[2] = upZ;
    right[0] = direction[1] * up[2] - direction[2] * up[1];
    right[1] = direction[2] * up[0] - direction[0] * up[2];
    right[2] = direction[0] * up[1] - direction[1] * up[0];
    if (right[0] == 0 && right[1] == 0 && right[2] == 0) {
        right[0] = g_flPositionTargetFrameRightFallbackX;
    }
    up[0] = right[1] * direction[2] - right[2] * direction[1];
    up[1] = right[2] * direction[0] - right[0] * direction[2];
    up[2] = right[0] * direction[1] - right[1] * direction[0];
    if (up[0] == 0 && up[1] == 0 && up[2] == 0) {
        up[0] = g_flPositionTargetFrameUpFallbackX;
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

    words = (u32 *)&orientation;
    words[6] = 0;
    words[7] = 1;
    words[14] = 0;
    first = (s32)(right[0] * g_flPositionTargetFrameFixedScale);
    second = (s32)(right[1] * g_flPositionTargetFrameFixedScale);
    third = (s32)(right[2] * g_flPositionTargetFrameFixedScale);
    words[0] = (first & GU_MTX_INTEGER_MASK) | (second >> GU_MTX_FRACTION_BITS);
    words[1] = third & GU_MTX_INTEGER_MASK;
    words[8] = (first << GU_MTX_FRACTION_BITS) | (second & GU_MTX_FRACTION_MASK);
    words[9] = third << GU_MTX_FRACTION_BITS;
    first = (s32)(up[0] * g_flPositionTargetFrameFixedScale);
    second = (s32)(up[1] * g_flPositionTargetFrameFixedScale);
    third = (s32)(up[2] * g_flPositionTargetFrameFixedScale);
    words[2] = (first & GU_MTX_INTEGER_MASK) | (second >> GU_MTX_FRACTION_BITS);
    words[3] = third & GU_MTX_INTEGER_MASK;
    words[10] = (first << GU_MTX_FRACTION_BITS) | (second & GU_MTX_FRACTION_MASK);
    words[11] = third << GU_MTX_FRACTION_BITS;
    first = (s32)(direction[0] * g_flPositionTargetFrameFixedScale);
    second = (s32)(direction[1] * g_flPositionTargetFrameFixedScale);
    third = (s32)(direction[2] * g_flPositionTargetFrameFixedScale);
    words[4] = (first & GU_MTX_INTEGER_MASK) | (second >> GU_MTX_FRACTION_BITS);
    words[5] = third & GU_MTX_INTEGER_MASK;
    words[12] = (first << GU_MTX_FRACTION_BITS) | (second & GU_MTX_FRACTION_MASK);
    words[13] = third << GU_MTX_FRACTION_BITS;
    words[15] = 0;
    guMtxCatL((u32 *)&orientation, (u32 *)&translation, (u32 *)matrix);
}
