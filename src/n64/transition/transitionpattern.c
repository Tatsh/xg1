#include "n64/transition/transitionpattern.h"

void RenderScreenTransitionPattern(s32 red, s32 green, s32 blue) {
    s32 i;
    s32 widthOrRow;
    s32 x;
    if (g_nScreenTransitionPattern < 0) {
        ClearFramebufferToRgb(red, green, blue);
        return;
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PRIM);
    gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_NONE);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, TRANSITION_DEPTH_RENDER_MODE, G_RM_NOOP2);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, 0, 0, 0);
    gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, 0, 0);
    switch (g_nScreenTransitionPattern) {
    case TRANSITION_LEFT_TO_RIGHT:
        gSPTextureRectangle(
            g_pGraphicsCommandWriteCursor++,
            0,
            0,
            (((TRANSITION_WIDTH * g_nScreenTransitionProgressFixed16) / TRANSITION_FIXED_ONE)
             << G_TEXTURE_IMAGE_FRAC),
            ((TRANSITION_HEIGHT) << G_TEXTURE_IMAGE_FRAC),
            G_TX_RENDERTILE,
            0,
            0,
            0,
            0);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetPrimColor(
            g_pGraphicsCommandWriteCursor++, 0, 0, red, green, blue, TRANSITION_OPAQUE_ALPHA);
        gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, TRANSITION_FAR_DEPTH, 0);
        if (g_nScreenTransitionDepthOnly) {
            gDPSetRenderMode(
                g_pGraphicsCommandWriteCursor++, TRANSITION_DEPTH_RENDER_MODE, G_RM_NOOP2);
        } else {
            gDPSetRenderMode(
                g_pGraphicsCommandWriteCursor++, TRANSITION_COLOR_RENDER_MODE, G_RM_NOOP2);
        }
        gSPTextureRectangle(
            g_pGraphicsCommandWriteCursor++,
            (((TRANSITION_WIDTH * g_nScreenTransitionProgressFixed16) / TRANSITION_FIXED_ONE)
             << G_TEXTURE_IMAGE_FRAC),
            0,
            ((TRANSITION_WIDTH) << G_TEXTURE_IMAGE_FRAC),
            ((TRANSITION_HEIGHT) << G_TEXTURE_IMAGE_FRAC),
            G_TX_RENDERTILE,
            0,
            0,
            0,
            0);
        break;
    case TRANSITION_RIGHT_TO_LEFT:
        gSPTextureRectangle(
            g_pGraphicsCommandWriteCursor++,
            (((TRANSITION_WIDTH * (TRANSITION_FIXED_ONE - g_nScreenTransitionProgressFixed16)) /
              TRANSITION_FIXED_ONE)
             << G_TEXTURE_IMAGE_FRAC),
            0,
            ((TRANSITION_WIDTH) << G_TEXTURE_IMAGE_FRAC),
            ((TRANSITION_HEIGHT) << G_TEXTURE_IMAGE_FRAC),
            G_TX_RENDERTILE,
            0,
            0,
            0,
            0);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetPrimColor(
            g_pGraphicsCommandWriteCursor++, 0, 0, red, green, blue, TRANSITION_OPAQUE_ALPHA);
        gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, TRANSITION_FAR_DEPTH, 0);
        if (g_nScreenTransitionDepthOnly) {
            gDPSetRenderMode(
                g_pGraphicsCommandWriteCursor++, TRANSITION_DEPTH_RENDER_MODE, G_RM_NOOP2);
        } else {
            gDPSetRenderMode(
                g_pGraphicsCommandWriteCursor++, TRANSITION_COLOR_RENDER_MODE, G_RM_NOOP2);
        }
        gSPTextureRectangle(
            g_pGraphicsCommandWriteCursor++,
            0,
            0,
            (((TRANSITION_WIDTH * (TRANSITION_FIXED_ONE - g_nScreenTransitionProgressFixed16)) /
              TRANSITION_FIXED_ONE)
             << G_TEXTURE_IMAGE_FRAC),
            ((TRANSITION_HEIGHT) << G_TEXTURE_IMAGE_FRAC),
            G_TX_RENDERTILE,
            0,
            0,
            0,
            0);
        break;
    case TRANSITION_TOP_TO_BOTTOM:
        gSPTextureRectangle(
            g_pGraphicsCommandWriteCursor++,
            0,
            0,
            ((TRANSITION_WIDTH) << G_TEXTURE_IMAGE_FRAC),
            (((TRANSITION_HEIGHT * g_nScreenTransitionProgressFixed16) / TRANSITION_FIXED_ONE)
             << G_TEXTURE_IMAGE_FRAC),
            G_TX_RENDERTILE,
            0,
            0,
            0,
            0);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetPrimColor(
            g_pGraphicsCommandWriteCursor++, 0, 0, red, green, blue, TRANSITION_OPAQUE_ALPHA);
        gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, TRANSITION_FAR_DEPTH, 0);
        if (g_nScreenTransitionDepthOnly) {
            gDPSetRenderMode(
                g_pGraphicsCommandWriteCursor++, TRANSITION_DEPTH_RENDER_MODE, G_RM_NOOP2);
        } else {
            gDPSetRenderMode(
                g_pGraphicsCommandWriteCursor++, TRANSITION_COLOR_RENDER_MODE, G_RM_NOOP2);
        }
        gSPTextureRectangle(
            g_pGraphicsCommandWriteCursor++,
            0,
            (((TRANSITION_HEIGHT * g_nScreenTransitionProgressFixed16) / TRANSITION_FIXED_ONE)
             << G_TEXTURE_IMAGE_FRAC),
            ((TRANSITION_WIDTH) << G_TEXTURE_IMAGE_FRAC),
            ((TRANSITION_HEIGHT) << G_TEXTURE_IMAGE_FRAC),
            G_TX_RENDERTILE,
            0,
            0,
            0,
            0);
        break;
    case TRANSITION_BOTTOM_TO_TOP:
        gSPTextureRectangle(
            g_pGraphicsCommandWriteCursor++,
            0,
            (((TRANSITION_HEIGHT * (TRANSITION_FIXED_ONE - g_nScreenTransitionProgressFixed16)) /
              TRANSITION_FIXED_ONE)
             << G_TEXTURE_IMAGE_FRAC),
            ((TRANSITION_WIDTH) << G_TEXTURE_IMAGE_FRAC),
            ((TRANSITION_HEIGHT) << G_TEXTURE_IMAGE_FRAC),
            G_TX_RENDERTILE,
            0,
            0,
            0,
            0);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetPrimColor(
            g_pGraphicsCommandWriteCursor++, 0, 0, red, green, blue, TRANSITION_OPAQUE_ALPHA);
        gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, TRANSITION_FAR_DEPTH, 0);
        if (g_nScreenTransitionDepthOnly) {
            gDPSetRenderMode(
                g_pGraphicsCommandWriteCursor++, TRANSITION_DEPTH_RENDER_MODE, G_RM_NOOP2);
        } else {
            gDPSetRenderMode(
                g_pGraphicsCommandWriteCursor++, TRANSITION_COLOR_RENDER_MODE, G_RM_NOOP2);
        }
        gSPTextureRectangle(
            g_pGraphicsCommandWriteCursor++,
            0,
            0,
            ((TRANSITION_WIDTH) << G_TEXTURE_IMAGE_FRAC),
            (((TRANSITION_HEIGHT * (TRANSITION_FIXED_ONE - g_nScreenTransitionProgressFixed16)) /
              TRANSITION_FIXED_ONE)
             << G_TEXTURE_IMAGE_FRAC),
            G_TX_RENDERTILE,
            0,
            0,
            0,
            0);
        break;
    case TRANSITION_VERTICAL_STRIPS:
        for (i = 0; i < TRANSITION_STRIP_COUNT; i++) {
            widthOrRow = (TRANSITION_STRIP_WIDTH * g_nScreenTransitionProgressFixed16) /
                         TRANSITION_FIXED_ONE;
            x = i * TRANSITION_STRIP_WIDTH + (TRANSITION_STRIP_WIDTH - widthOrRow) / 2;
            gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                                ((x) << G_TEXTURE_IMAGE_FRAC),
                                0,
                                ((x + widthOrRow - 1) << G_TEXTURE_IMAGE_FRAC),
                                ((TRANSITION_HEIGHT) << G_TEXTURE_IMAGE_FRAC),
                                G_TX_RENDERTILE,
                                0,
                                0,
                                0,
                                0);
        }
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetPrimColor(
            g_pGraphicsCommandWriteCursor++, 0, 0, red, green, blue, TRANSITION_OPAQUE_ALPHA);
        gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, TRANSITION_FAR_DEPTH, 0);
        if (g_nScreenTransitionDepthOnly) {
            gDPSetRenderMode(
                g_pGraphicsCommandWriteCursor++, TRANSITION_DEPTH_RENDER_MODE, G_RM_NOOP2);
        } else {
            gDPSetRenderMode(
                g_pGraphicsCommandWriteCursor++, TRANSITION_COLOR_RENDER_MODE, G_RM_NOOP2);
        }
        for (i = 0; i < TRANSITION_STRIP_COUNT; i++) {
            widthOrRow = (TRANSITION_STRIP_WIDTH * g_nScreenTransitionProgressFixed16) /
                         TRANSITION_FIXED_ONE;
            x = i * TRANSITION_STRIP_WIDTH + (TRANSITION_STRIP_WIDTH - widthOrRow) / 2;
            gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                                ((x + widthOrRow) << G_TEXTURE_IMAGE_FRAC),
                                0,
                                ((x + TRANSITION_STRIP_WIDTH) << G_TEXTURE_IMAGE_FRAC),
                                ((TRANSITION_HEIGHT) << G_TEXTURE_IMAGE_FRAC),
                                G_TX_RENDERTILE,
                                0,
                                0,
                                0,
                                0);
        }
        break;
    case TRANSITION_DISSOLVE:
        /* The original transposes the lookup and reads into the following text. */
        for (x = 0; x < TRANSITION_TILE_COLUMNS; x++) {
            for (widthOrRow = 0; widthOrRow < TRANSITION_TILE_ROWS; widthOrRow++) {
                if (g_aabScreenTransitionTileOrder[x][widthOrRow] <
                    (TRANSITION_TILE_COUNT * g_nScreenTransitionProgressFixed16) /
                        TRANSITION_FIXED_ONE) {
                    gSPTextureRectangle(
                        g_pGraphicsCommandWriteCursor++,
                        ((x * TRANSITION_TILE_WIDTH) << G_TEXTURE_IMAGE_FRAC),
                        ((widthOrRow * TRANSITION_TILE_HEIGHT) << G_TEXTURE_IMAGE_FRAC),
                        (((x + 1) * TRANSITION_TILE_WIDTH) << G_TEXTURE_IMAGE_FRAC),
                        (((widthOrRow + 1) * TRANSITION_TILE_HEIGHT) << G_TEXTURE_IMAGE_FRAC),
                        G_TX_RENDERTILE,
                        0,
                        0,
                        0,
                        0);
                }
            }
        }
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetPrimColor(
            g_pGraphicsCommandWriteCursor++, 0, 0, red, green, blue, TRANSITION_OPAQUE_ALPHA);
        gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, TRANSITION_FAR_DEPTH, 0);
        if (g_nScreenTransitionDepthOnly) {
            gDPSetRenderMode(
                g_pGraphicsCommandWriteCursor++, TRANSITION_DEPTH_RENDER_MODE, G_RM_NOOP2);
        } else {
            gDPSetRenderMode(
                g_pGraphicsCommandWriteCursor++, TRANSITION_COLOR_RENDER_MODE, G_RM_NOOP2);
        }
        for (x = 0; x < TRANSITION_TILE_COLUMNS; x++) {
            for (widthOrRow = 0; widthOrRow < TRANSITION_TILE_ROWS; widthOrRow++) {
                if (g_aabScreenTransitionTileOrder[x][widthOrRow] >
                    (TRANSITION_TILE_COUNT * g_nScreenTransitionProgressFixed16) /
                        TRANSITION_FIXED_ONE) {
                    gSPTextureRectangle(
                        g_pGraphicsCommandWriteCursor++,
                        ((x * TRANSITION_TILE_WIDTH) << G_TEXTURE_IMAGE_FRAC),
                        ((widthOrRow * TRANSITION_TILE_HEIGHT) << G_TEXTURE_IMAGE_FRAC),
                        (((x + 1) * TRANSITION_TILE_WIDTH) << G_TEXTURE_IMAGE_FRAC),
                        (((widthOrRow + 1) * TRANSITION_TILE_HEIGHT) << G_TEXTURE_IMAGE_FRAC),
                        G_TX_RENDERTILE,
                        0,
                        0,
                        0,
                        0);
                }
            }
        }
        break;
    case TRANSITION_DIAGONAL_CORNERS:
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_adMenuOrthographicProjection,
                  G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_sMenuIdentityMatrix,
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_PERSP);
        DrawTopLeftDiagonalScreenWipe(
            TRANSITION_FIXED_ONE - g_nScreenTransitionProgressFixed16, red, green, blue, 1);
        DrawBottomRightDiagonalScreenWipe(
            TRANSITION_FIXED_ONE - g_nScreenTransitionProgressFixed16, red, green, blue, 1);
        break;
    case TRANSITION_DIAGONAL_FIRST_CORNER:
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_adMenuOrthographicProjection,
                  G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_sMenuIdentityMatrix,
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_PERSP);
        DrawTopLeftDiagonalScreenWipe(
            TRANSITION_MAX(
                TRANSITION_MIN(2 * (TRANSITION_FIXED_ONE - g_nScreenTransitionProgressFixed16),
                               TRANSITION_FIXED_ONE),
                0),
            red,
            green,
            blue,
            1);
        DrawBottomRightDiagonalScreenWipe(
            TRANSITION_MAX(
                TRANSITION_MIN(2 * g_nScreenTransitionProgressFixed16, TRANSITION_FIXED_ONE), 0),
            red,
            green,
            blue,
            0);
        break;
    case TRANSITION_DIAGONAL_SECOND_CORNER:
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_adMenuOrthographicProjection,
                  G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_sMenuIdentityMatrix,
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_PERSP);
        DrawTopLeftDiagonalScreenWipe(
            TRANSITION_MAX(
                TRANSITION_MIN(2 * g_nScreenTransitionProgressFixed16, TRANSITION_FIXED_ONE), 0),
            red,
            green,
            blue,
            0);
        DrawBottomRightDiagonalScreenWipe(
            TRANSITION_MAX(
                TRANSITION_MIN(2 * (TRANSITION_FIXED_ONE - g_nScreenTransitionProgressFixed16),
                               TRANSITION_FIXED_ONE),
                0),
            red,
            green,
            blue,
            1);
        break;
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PIXEL);
    gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_PERSP);
}
