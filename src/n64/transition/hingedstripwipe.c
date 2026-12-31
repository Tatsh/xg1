#include "n64/transition/hingedstripwipe.h"

void DrawAlternatingHingedStripWipe(s32 progress, s32 red, s32 green, s32 blue) {
    s32 strip;
    s32 y;
    u32 redGreen;
    u32 alpha;
    u32 blendedRed;
    f32 phase, roll;
    u32 firstColor, secondColor;
    Mtx *transform;

    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_sMenuPerspectiveViewProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPPerspNormalize(g_pGraphicsCommandWriteCursor++, g_wMenuPerspectiveNormalization);
    for (strip = 0; strip < HINGE_WIPE_STRIP_COUNT; strip++) {
        if (strip & 1) {
            phase = HINGE_WIPE_MAX(
                HINGE_WIPE_MIN(HINGE_WIPE_PHASE(progress, strip), HINGE_WIPE_PHASE_FULL), 0.0f);
        } else {
            phase = HINGE_WIPE_MAX(
                HINGE_WIPE_MIN(HINGE_WIPE_PHASE(progress, HINGE_WIPE_STRIP_COUNT - 1 - strip),
                               HINGE_WIPE_PHASE_FULL),
                0.0f);
        }
        roll = (HINGE_WIPE_PHASE_FULL - phase) * HINGE_WIPE_DEGREES_PER_PHASE;
        firstColor =
            (u32)red | ((u32)green << 8) | ((u32)blue << 16) | ((u32)HINGE_WIPE_COLOR_MAX << 24);
        blendedRed =
            HINGE_WIPE_COLOR(red * phase * HINGE_WIPE_COLOR_RECIPROCAL +
                             (HINGE_WIPE_COLOR_MAX - red) * (HINGE_WIPE_PHASE_FULL - phase) *
                                 HINGE_WIPE_COLOR_RECIPROCAL);
        redGreen = blendedRed;
        redGreen |=
            HINGE_WIPE_COLOR(green * phase * HINGE_WIPE_COLOR_RECIPROCAL +
                             (HINGE_WIPE_COLOR_MAX - green) * (HINGE_WIPE_PHASE_FULL - phase) *
                                 HINGE_WIPE_COLOR_RECIPROCAL)
            << 8;
        alpha = (u32)phase << 24;
        secondColor =
            redGreen |
            (HINGE_WIPE_COLOR(blue * phase * HINGE_WIPE_COLOR_RECIPROCAL +
                              (HINGE_WIPE_COLOR_MAX - blue) * (HINGE_WIPE_PHASE_FULL - phase) *
                                  HINGE_WIPE_COLOR_RECIPROCAL)
             << 16) |
            alpha;
        transform = &g_pMenuGraphicsFrame->matrices[g_pMenuGraphicsFrame->matrixCount++];
        if (strip & 1) {
            guPosition(
                (u32 *)transform, roll, 0.0f, 0.0f, HINGE_WIPE_MATRIX_SCALE, 0.0f, 0.0f, 0.0f);
            y = 0;
        } else {
            guPosition((u32 *)transform,
                       -roll,
                       0.0f,
                       0.0f,
                       HINGE_WIPE_MATRIX_SCALE,
                       0.0f,
                       HINGE_WIPE_HEIGHT,
                       0.0f);
            firstColor ^= secondColor;
            secondColor ^= firstColor;
            firstColor ^= secondColor;
            y = HINGE_WIPE_REVERSED_LOCAL_Y;
        }
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  transform,
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                (s16)(strip * HINGE_WIPE_STRIP_WIDTH),
                                y,
                                HINGE_WIPE_STRIP_WIDTH,
                                HINGE_WIPE_HEIGHT,
                                0,
                                0,
                                0,
                                firstColor,
                                firstColor,
                                secondColor,
                                secondColor);
        FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
    }
}
