#include "n64/drafts/diagonalbarwipe.h"

void DrawDiagonalRotatingBarWipe(
    s32 progress, s32 red, s32 green, s32 blue, s32 positiveYaw, s32 reverse) {
    Mtx rotation;
    Mtx diagonal;
    Mtx offset;
    Mtx center;
    Mtx *transform;
    s32 strip;
    f32 phase;
    f32 pitch;
    f32 length;
    u32 leftColor;
    u32 rightColor;

    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
    length = __builtin_sqrtf(BAR_WIPE_DIAGONAL_SQUARED);
    for (strip = 0; strip < BAR_WIPE_STRIP_COUNT; strip++) {
        phase = BAR_WIPE_MAX(
            BAR_WIPE_MIN(BAR_WIPE_PHASE(progress, strip, reverse), BAR_WIPE_PHASE_FULL), 0.0f);
        pitch = (BAR_WIPE_PHASE_FULL - phase) * BAR_WIPE_DEGREES_PER_PHASE;
        if (phase > 0.0f) {
            leftColor = red | (green << 8) | (blue << 16) | ((u32)phase << 24);
            rightColor = BAR_WIPE_COLOR(red * phase * BAR_WIPE_COLOR_RECIPROCAL +
                                        (BAR_WIPE_COLOR_MAX - red) * (BAR_WIPE_PHASE_FULL - phase) *
                                            BAR_WIPE_COLOR_RECIPROCAL);
            rightColor |=
                BAR_WIPE_COLOR(green * phase * BAR_WIPE_COLOR_RECIPROCAL +
                               (BAR_WIPE_COLOR_MAX - green) * (BAR_WIPE_PHASE_FULL - phase) *
                                   BAR_WIPE_COLOR_RECIPROCAL)
                << 8;
            rightColor |=
                ((u32)phase << 24) |
                (BAR_WIPE_COLOR(blue * phase * BAR_WIPE_COLOR_RECIPROCAL +
                                (BAR_WIPE_COLOR_MAX - blue) * (BAR_WIPE_PHASE_FULL - phase) *
                                    BAR_WIPE_COLOR_RECIPROCAL)
                 << 16);
            transform = &g_pMenuGraphicsFrame->matrices[g_pMenuGraphicsFrame->matrixCount++];
            guRotateRPY((u32 *)&rotation, 0.0f, pitch, 0.0f);
            guTranslate(&offset,
                        strip * BAR_WIPE_STRIP_FRACTION * length - length * BAR_WIPE_HALF_EXTENT,
                        0.0f,
                        0.0f);
            guRotateRPY((u32 *)&diagonal,
                        0.0f,
                        0.0f,
                        positiveYaw ? BAR_WIPE_POSITIVE_YAW : BAR_WIPE_NEGATIVE_YAW);
            guTranslate(&center, BAR_WIPE_CENTER_X, BAR_WIPE_CENTER_Y, 0.0f);
            guMtxCatL((u32 *)&rotation, (u32 *)&offset, (u32 *)transform);
            guMtxCatL((u32 *)transform, (u32 *)&diagonal, (u32 *)transform);
            guMtxCatL((u32 *)transform, (u32 *)&center, (u32 *)transform);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      transform,
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            QueueMenuTexturedQuadXY(
                &g_pGraphicsCommandWriteCursor,
                (s16)(-(length * BAR_WIPE_STRIP_FRACTION) * BAR_WIPE_HALF_EXTENT),
                (s16)(-length * BAR_WIPE_HALF_EXTENT),
                (s16)(length * BAR_WIPE_STRIP_FRACTION),
                (s16)length,
                0,
                0,
                0,
                leftColor,
                rightColor,
                rightColor,
                leftColor);
            FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
        }
    }
}
