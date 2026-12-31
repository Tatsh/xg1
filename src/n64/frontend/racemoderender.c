#include "n64/frontend/racemoderender.h"

#include "common/sceneanimation.h"
#include "n64/frontend/modeselection.h"

enum {
    RACE_MODE_SCREEN_WIDTH = 320,
    RACE_MODE_SEPARATOR_X = 40,
    RACE_MODE_SEPARATOR_Y = 26,
    RACE_MODE_SEPARATOR_WIDTH = 280,
    RACE_MODE_SEPARATOR_HEIGHT = 3,
    RACE_MODE_TITLE_WIDTH = 260,
    RACE_MODE_SPRITE_SCALE = 0x10000,
    RACE_MODE_DECORATION_ALPHA = 128,
    RACE_MODE_HEADING_HEIGHT = 48,
    RACE_MODE_DIFFICULTY_HELP_TEXT = 103,
    RACE_MODE_TOP_TEXT_Y = 92,
    RACE_MODE_BOTTOM_TEXT_Y = 200,
    RACE_MODE_TOP_TEXT_OPACITY = 8,
    RACE_MODE_BOTTOM_TEXT_OPACITY = 48
};

void RenderRaceModeSelectionMenu(void *context) {
    MenuGraphicsFrame *frame = g_pMenuGraphicsFrame;
    Mtx *transform = &frame->matrices[frame->matrixCount++];
    const u16 *text;
    s32 x;

    RenderStandaloneSceneAnimationPlayback();
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_AA_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            RACE_MODE_SEPARATOR_X,
                            RACE_MODE_SEPARATOR_Y,
                            RACE_MODE_SEPARATOR_WIDTH,
                            RACE_MODE_SEPARATOR_HEIGHT,
                            0,
                            0,
                            0,
                            0,
                            0xffffffffU,
                            0xffffffffU,
                            0);
    FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
    guTranslate(transform, 0, g_nRaceModeTitleYFixed16 * g_dRaceModeTitleFixedToFloatScale, 0);
    gSPMatrix(
        g_pGraphicsCommandWriteCursor++, transform, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            0,
                            0,
                            RACE_MODE_TITLE_WIDTH,
                            RACE_MODE_SEPARATOR_HEIGHT,
                            0,
                            0,
                            0,
                            0xffffffffU,
                            0,
                            0,
                            0xffffffffU);
    FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
    BeginSpriteRendering(&g_pGraphicsCommandWriteCursor);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetPrimColor(
        g_pGraphicsCommandWriteCursor++, 0, 0, 255, 255, 255, RACE_MODE_DECORATION_ALPHA);
    RenderSpriteWithUniformScale(
        &g_pGraphicsCommandWriteCursor,
        GetResourceHandlePointer(g_wRaceModeSelectionDecorationSpriteHandle),
        0,
        208,
        96,
        RACE_MODE_SPRITE_SCALE);
    RenderSpriteWithUniformScale(
        &g_pGraphicsCommandWriteCursor,
        GetResourceHandlePointer(g_wRaceModeSelectionDecorationSpriteHandle),
        2,
        128,
        96,
        RACE_MODE_SPRITE_SCALE);
    RenderSpriteWithUniformScale(
        &g_pGraphicsCommandWriteCursor,
        GetResourceHandlePointer(g_wRaceModeSelectionDecorationSpriteHandle),
        1,
        1072,
        880,
        RACE_MODE_SPRITE_SCALE);
    RenderSpriteWithUniformScale(
        &g_pGraphicsCommandWriteCursor,
        GetResourceHandlePointer(g_wRaceModeSelectionDecorationSpriteHandle),
        3,
        1152,
        880,
        RACE_MODE_SPRITE_SCALE);
    EndSpriteRendering(&g_pGraphicsCommandWriteCursor);
    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor, "z", RACE_MODE_HEADING_HEIGHT);
    if (g_flRaceModeTopTextScroll >= 0) {
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  "clrs",
                                  0xffffff,
                                  RACE_MODE_TOP_TEXT_OPACITY,
                                  RACE_MODE_SCREEN_WIDTH - (s32)g_flRaceModeTopTextScroll,
                                  RACE_MODE_TOP_TEXT_Y,
                                  1,
                                  1,
                                  ResolveLocalizedMenuText(RACE_MODE_DIFFICULTY_HELP_TEXT));
    }
    if (g_flRaceModeBottomTextScroll >= 0) {
        text = ResolveLocalizedMenuText(RACE_MODE_DIFFICULTY_HELP_TEXT);
        x = (s32)g_flRaceModeBottomTextScroll + RACE_MODE_SCREEN_WIDTH;
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  "clrs",
                                  0,
                                  RACE_MODE_BOTTOM_TEXT_OPACITY,
                                  x - g_nRaceModeScrollingTextSpan,
                                  RACE_MODE_BOTTOM_TEXT_Y,
                                  1,
                                  1,
                                  text);
    }
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_NOISE);
    RenderMenuEntryLayers(g_adRaceModeSelectionMenuEntries, context);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_MAGICSQ);
}
