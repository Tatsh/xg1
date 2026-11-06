#include "resultscell.h"

s32 DrawAnimatedResultsCell(s32 width,
                            u16 handle,
                            s32 spriteIndex,
                            s32 spriteOffsetX,
                            s32 textInset,
                            s32 alignment,
                            s32 opacityOverride) {
    s32 x = g_nResultsCellX;
    s32 y = g_nResultsCellY;
    s32 slide = g_nResultsRowSlideOffsetX;
    s32 opacity = g_nResultsRowOpacity;
    f32 scale = RESULTS_CELL_SCALE_ONE;
    s32 flipAngle = g_nResultsCellIndex < g_nResultsFlipStartColumn ? 0 : g_nResultsRowFlipAngle;
    s32 drawn;
    s32 brightness;
    s32 leftTop, leftBottom, rightTop, rightBottom;
    f32 fraction;

    if (g_nResultsCellTextActive) {
        FinishResultsCellText();
    }
    if (g_nResultsCellIndex == g_nResultsFlipStartColumn && g_nResultsRowFlipAngle) {
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  g_pResultsRowFlipMatrix,
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    }
    if ((g_nResultsCellIndex >= g_nResultsFirstRevealColumn &&
         g_nResultsCellIndex <= g_nResultsLastRevealColumn) ||
        opacityOverride) {
        s32 reveal;

        slide = 0;
        if (opacityOverride) {
            reveal = opacityOverride;
        } else {
            reveal =
                (g_nResultsRowRevealTick - (((g_nResultsCellIndex - g_nResultsFirstRevealColumn) *
                                                 RESULTS_CELL_REVEAL_COLUMN_STEP +
                                             RESULTS_CELL_REVEAL_COLUMN_STEP) *
                                            RESULTS_CELL_REVEAL_TICKS) /
                                               RESULTS_CELL_REVEAL_DIVISOR) *
                RESULTS_CELL_REVEAL_OPACITY_STEP;
        }
        opacity = reveal;
        if (reveal <= 0) {
            opacity = RESULTS_CELL_HIDDEN;
        } else {
            if (opacity > RESULTS_CELL_OPAQUE) {
                opacity = RESULTS_CELL_OPAQUE;
            }
            scale = (f32)(RESULTS_CELL_OPAQUE - opacity) * RESULTS_CELL_ZOOM_OPACITY_SCALE +
                    RESULTS_CELL_ZOOM_BASE;
            scale *= scale;
        }
    }
    if (width <= 0) {
        width = g_nPostRaceResultsX + g_nPostRaceResultsWidth - g_nResultsCellX;
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
    brightness = flipAngle;
    if (RESULTS_CELL_HALF_TURN - flipAngle < 0) {
        brightness = RESULTS_CELL_FULL_TURN - flipAngle;
    }
    fraction =
        (f32)(x - g_nPostRaceResultsX - RESULTS_CELL_GRADIENT_OFFSET) / g_nPostRaceResultsWidth;
    leftTop = RESULTS_CLAMP((s32)(fraction * RESULTS_CELL_GRADIENT_TOP_RIGHT +
                                  (1.0 - fraction) * RESULTS_CELL_GRADIENT_TOP_LEFT) +
                            brightness);
    leftBottom = RESULTS_CLAMP((s32)(fraction * RESULTS_CELL_GRADIENT_BOTTOM_RIGHT +
                                     (1.0 - fraction) * RESULTS_CELL_GRADIENT_BOTTOM_LEFT) +
                               brightness);
    fraction = (f32)(x + width - (g_nPostRaceResultsX - RESULTS_CELL_GRADIENT_OFFSET)) /
               g_nPostRaceResultsWidth;
    rightTop = RESULTS_CLAMP((s32)(fraction * RESULTS_CELL_GRADIENT_TOP_RIGHT +
                                   (1.0 - fraction) * RESULTS_CELL_GRADIENT_TOP_LEFT) +
                             brightness);
    rightBottom = RESULTS_CLAMP((s32)(fraction * RESULTS_CELL_GRADIENT_BOTTOM_RIGHT +
                                      (1.0 - fraction) * RESULTS_CELL_GRADIENT_BOTTOM_LEFT) +
                                brightness);
    QueueMenuTexturedQuadXY(
        &g_pGraphicsCommandWriteCursor,
        (s16)(x + g_nResultsRowSlideOffsetX),
        (s16)y,
        (s16)width,
        (s16)g_nPostRaceResultsRowHeight,
        0,
        0,
        0,
        RESULTS_CELL_GRAY_RGB(leftTop) | ((u32)(g_nResultsRowOpacity / 2) << 24),
        RESULTS_CELL_GRAY_RGB(rightTop) | ((u32)(g_nResultsRowOpacity / 2) << 24),
        RESULTS_CELL_GRAY_RGB(rightBottom) | ((u32)(g_nResultsRowOpacity / 2) << 24),
        RESULTS_CELL_GRAY_RGB(leftBottom) | ((u32)(g_nResultsRowOpacity / 2) << 24));
    FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
    if (opacity <= 0) {
        drawn = 0;
    } else {
        if (handle) {
            BeginSpriteRendering(&g_pGraphicsCommandWriteCursor);
            EnableBatchedSpriteQuadDrawing(&g_pGraphicsCommandWriteCursor, 0);
            gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
            gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_MODULATEIA, G_CC_MODULATEIA);
            g_dwSpriteTopLeftColor = g_dwSpriteBottomLeftColor =
                spriteOffsetX >= 0 ? ((u32)opacity << 24) | RESULTS_CELL_WHITE_RGB :
                                     RESULTS_CELL_WHITE_RGB;
            g_dwSpriteTopRightColor = g_dwSpriteBottomRightColor =
                spriteOffsetX < 0 ? ((u32)opacity << 24) | RESULTS_CELL_WHITE_RGB :
                                    RESULTS_CELL_WHITE_RGB;
            if (spriteOffsetX < 0) {
                spriteOffsetX += width;
            }
            RenderSpriteWithUniformScale(
                &g_pGraphicsCommandWriteCursor,
                GetResourceHandlePointer(handle),
                spriteIndex,
                (s16)((x + slide + spriteOffsetX) * RESULTS_CELL_SUBPIXELS),
                (s16)((y + g_nPostRaceResultsRowHeight / 2) * RESULTS_CELL_SUBPIXELS),
                RESULTS_CELL_SPRITE_SCALE);
            EndSpriteRendering(&g_pGraphicsCommandWriteCursor);
        }
        if (textInset < 0) {
            x += slide;
            textInset = -textInset;
        } else {
            x += slide + textInset;
        }
        y = y + RESULTS_CELL_TEXT_BASELINE +
            g_nPostRaceResultsRowHeight * RESULTS_CELL_BASELINE_NUMERATOR /
                RESULTS_CELL_BASELINE_DIVISOR;
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        if (__builtin_fabs((f64)scale - 1.0) > RESULTS_CELL_SCALE_EPSILON) {
            MenuGraphicsFrame *frame;
            Mtx *matrix;
            s32 centerX;

            frame = g_pMenuGraphicsFrame;
            matrix = &frame->matrices[frame->matrixCount++];
            centerX = g_nResultsCellX + width / 2;
            x -= centerX;
            guPosition((u32 *)matrix, 0, 0, 0, scale, centerX, y, 0);
            y = 0;
            gSPMatrix(
                g_pGraphicsCommandWriteCursor++, matrix, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            SetFontQuadRenderMode(&g_pGraphicsCommandWriteCursor, 0);
        } else {
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      &g_sMenuIdentityMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            if (flipAngle) {
                SetFontQuadRenderMode(&g_pGraphicsCommandWriteCursor, 0);
            }
        }
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  "/zclmr",
                                  RESULTS_CELL_FONT_HEIGHT,
                                  g_dwResultsRowTextColor,
                                  opacity,
                                  alignment,
                                  x,
                                  y,
                                  width - textInset,
                                  RESULTS_CELL_TEXT_REGION_HEIGHT);
        g_nResultsCellTextActive = 1;
        drawn = 1;
    }
    g_nResultsCellX += width;
    g_nResultsCellIndex++;
    return drawn;
}
