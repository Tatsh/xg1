#include "n64/transition/scatterwipe.h"

#include "common/random.h"
#include "n64/libultra/include/gu.h"

void DrawScatteredTileScreenWipe(s32 progress, s32 red, s32 green, s32 blue) {
    s32 row, column, x, y, quadratic, depth, yaw, brightness;
    s32 scaledProgress;
    Mtx *matrix;

    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_sMenuPerspectiveViewProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPPerspNormalize(g_pGraphicsCommandWriteCursor++, g_wMenuPerspectiveNormalization);
    quadratic = (SCATTER_WIPE_COLOR_MAX - progress) * (SCATTER_WIPE_COLOR_MAX - progress);
    row = 0;
    scaledProgress = progress * SCATTER_WIPE_BRIGHTNESS_RATE;
    for (y = SCATTER_WIPE_FIRST_CENTER; row < SCATTER_WIPE_ROWS;
         y += SCATTER_WIPE_GRID_STEP, row++) {
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
        register f32 tilt __asm__("$f20");
        register Gfx **cursor __asm__("$22");
#else
        f32 tilt;
        Gfx **cursor;
#endif
        column = 0;
        tilt = 0.0f;
        cursor = &g_pGraphicsCommandWriteCursor;
        for (x = SCATTER_WIPE_FIRST_CENTER; column < SCATTER_WIPE_COLUMNS;
             x += SCATTER_WIPE_GRID_STEP, column++) {
            SeedMixed64RandomGenerator((column + row) * g_qwFrontendWipeRandomSeed);
            depth = ((s32)(NextMixed64RandomValue() & SCATTER_WIPE_DEPTH_MASK) -
                     SCATTER_WIPE_DEPTH_BIAS) *
                    quadratic / SCATTER_WIPE_QUADRATIC_DIVISOR;
            yaw =
                ((s32)(NextMixed64RandomValue() & SCATTER_WIPE_YAW_MASK) - SCATTER_WIPE_YAW_BIAS) *
                quadratic / SCATTER_WIPE_QUADRATIC_DIVISOR;
            if ((column + row) & 1) {
                brightness = SCATTER_WIPE_COLOR_MAX;
            } else if (SCATTER_WIPE_MIN(scaledProgress - SCATTER_WIPE_BRIGHTNESS_DELAY,
                                        SCATTER_WIPE_COLOR_MAX) > 0) {
                brightness = SCATTER_WIPE_MIN(scaledProgress - SCATTER_WIPE_BRIGHTNESS_DELAY,
                                              SCATTER_WIPE_COLOR_MAX);
            } else {
                brightness = 0;
            }
            brightness =
                brightness | (brightness << 8) | (brightness << 16) | ((u32)progress << 24);
            matrix = &g_pMenuGraphicsFrame->matrices[g_pMenuGraphicsFrame->matrixCount++];
            guPosition((u32 *)matrix, tilt, tilt, yaw, g_flScatteredWipeMatrixScale, x, y, depth);
            gSPMatrix((*cursor)++, matrix, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            QueueMenuTexturedQuadXY(cursor,
                                    -SCATTER_WIPE_HALF_EXTENT,
                                    -SCATTER_WIPE_HALF_EXTENT,
                                    SCATTER_WIPE_HALF_EXTENT * 2,
                                    SCATTER_WIPE_HALF_EXTENT * 2,
                                    0,
                                    0,
                                    0,
                                    brightness,
                                    brightness,
                                    brightness,
                                    brightness);
            FlushMenuQuadBatch(cursor);
        }
    }
}
