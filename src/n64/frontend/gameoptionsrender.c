#include "common/sceneanimation.h"
#include "n64/frontend/gameoptions.h"
#include "n64/frontend/menuquad.h"
#include "n64/resource/localization.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

enum {
    GAME_OPTIONS_TITLE_TEXT = 0x7e,
    GAME_OPTIONS_TITLE_Y = 32,
    GAME_OPTIONS_SCREEN_WIDTH = 320,
    GAME_OPTIONS_TITLE_HEIGHT = 1,
    GAME_OPTIONS_FONT_HEIGHT = 16,
    GAME_OPTIONS_TOP_SEPARATOR_Y = 40,
    GAME_OPTIONS_BOTTOM_SEPARATOR_Y = 220,
    GAME_OPTIONS_SEPARATOR_HEIGHT = 2,
    GAME_OPTIONS_FULL_OPACITY = 255
};

#define GAME_OPTIONS_DEFAULT_TEXT_RGB 0x00c0c0c0U
#define GAME_OPTIONS_SECONDARY_TEXT_RGB 0x0000ffffU
#define GAME_OPTIONS_WHITE_RGB 0x00ffffffU
#define GAME_OPTIONS_WHITE 0xffffffffU
#define GAME_OPTIONS_SEPARATOR_DIM 0x20404040U

extern u32 g_dwMenuWidgetDefaultTextColorRgb;
extern u32 g_dwMenuWidgetSecondaryTextColorRgb;
extern s32 g_nMenuWidgetFontPixelHeight;
extern s32 g_nMenuWidgetTextOpacity;
extern const char g_szGameOptionsHeadingFormat[];

void RenderGameOptionsMenu(void *context) {
    Gfx **displayList = &g_pGraphicsCommandWriteCursor;

    RenderStandaloneSceneAnimationPlayback();
    g_dwMenuWidgetDefaultTextColorRgb = GAME_OPTIONS_DEFAULT_TEXT_RGB;
    g_dwMenuWidgetSecondaryTextColorRgb = GAME_OPTIONS_SECONDARY_TEXT_RGB;
    g_nMenuWidgetTextOpacity = GAME_OPTIONS_FULL_OPACITY;
    g_nMenuWidgetFontPixelHeight = GAME_OPTIONS_FONT_HEIGHT;
    RenderMenuEntryLayers(g_adGameOptionsMenuEntries, context);

    BeginFontRendering(displayList);
    RenderFormattedStyledText(displayList,
                              g_szGameOptionsHeadingFormat,
                              0,
                              GAME_OPTIONS_TITLE_Y,
                              GAME_OPTIONS_SCREEN_WIDTH,
                              GAME_OPTIONS_TITLE_HEIGHT,
                              FONT_ALIGN_CENTER,
                              GAME_OPTIONS_FONT_HEIGHT,
                              GAME_OPTIONS_WHITE_RGB,
                              ResolveLocalizedMenuText(GAME_OPTIONS_TITLE_TEXT));
    EndFontRendering(displayList);

    gDPPipeSync((*displayList)++);
    gDPSetRenderMode((*displayList)++, G_RM_AA_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineMode((*displayList)++, G_CC_SHADE, G_CC_SHADE);
    QueueMenuTexturedQuadXY(displayList,
                            0,
                            GAME_OPTIONS_TOP_SEPARATOR_Y,
                            GAME_OPTIONS_SCREEN_WIDTH,
                            GAME_OPTIONS_SEPARATOR_HEIGHT,
                            0,
                            0,
                            0,
                            GAME_OPTIONS_SEPARATOR_DIM,
                            GAME_OPTIONS_WHITE,
                            GAME_OPTIONS_WHITE,
                            GAME_OPTIONS_SEPARATOR_DIM);
    QueueMenuTexturedQuadXY(displayList,
                            0,
                            GAME_OPTIONS_BOTTOM_SEPARATOR_Y,
                            GAME_OPTIONS_SCREEN_WIDTH,
                            GAME_OPTIONS_SEPARATOR_HEIGHT,
                            0,
                            0,
                            0,
                            GAME_OPTIONS_WHITE,
                            GAME_OPTIONS_SEPARATOR_DIM,
                            GAME_OPTIONS_SEPARATOR_DIM,
                            GAME_OPTIONS_WHITE);
    FlushMenuQuadBatch(displayList);
}
