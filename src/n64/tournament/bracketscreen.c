#include "n64/tournament/bracketscreen.h"

#include "n64/frontend/menubackground.h"
#include "n64/frontend/menuquad.h"
#include "n64/resource/localization.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"
#include "n64/tournament/bracketbackground.h"
#include "n64/tournament/bracketsubtree.h"

enum {
    BRACKET_SCREEN_MEDIUM_ENTRANTS = 9,
    BRACKET_SCREEN_SMALL_ENTRANTS = 5,
    BRACKET_SCREEN_PAIR_ENTRANTS = 3,
    BRACKET_SCREEN_LARGE_X = 228,
    BRACKET_SCREEN_MEDIUM_X = 212,
    BRACKET_SCREEN_SMALL_X = 172,
    BRACKET_SCREEN_PAIR_X = 132,
    BRACKET_SCREEN_CENTER_Y = 120,
    BRACKET_SCREEN_ROOT_OFFSET = 2,
    BRACKET_SCREEN_HEADING_TEXT = 0x5c,
    BRACKET_SCREEN_HEADING_Y = 32,
    BRACKET_SCREEN_WIDTH = 320,
    BRACKET_SCREEN_HEADING_REGION_HEIGHT = 1,
    BRACKET_SCREEN_FONT_HEIGHT = 16,
    BRACKET_SCREEN_TOP_SEPARATOR_Y = 40,
    BRACKET_SCREEN_BOTTOM_SEPARATOR_Y = 220,
    BRACKET_SCREEN_SEPARATOR_HEIGHT = 2
};

#define BRACKET_SCREEN_RGB_WHITE 0x00ffffffU
#define BRACKET_SCREEN_WHITE 0xffffffffU
#define BRACKET_SCREEN_DIM 0x20404040U

void RenderTournamentBracketScreen(MenuControllerInput *input, s32 active) {
    s32 x;

    DrawAnimatedMenuBackground(0, 0, 0, PROCEDURAL_MENU_MAX_OPACITY);
    RenderTournamentBracketBackgroundModel();
    if (g_nTournamentEntrantCount >= BRACKET_SCREEN_MEDIUM_ENTRANTS) {
        x = BRACKET_SCREEN_LARGE_X;
    } else if (g_nTournamentEntrantCount >= BRACKET_SCREEN_SMALL_ENTRANTS) {
        x = BRACKET_SCREEN_MEDIUM_X;
    } else {
        x = g_nTournamentEntrantCount >= BRACKET_SCREEN_PAIR_ENTRANTS ? BRACKET_SCREEN_SMALL_X :
                                                                        BRACKET_SCREEN_PAIR_X;
    }
    DrawTournamentBracketSubtree(x,
                                 BRACKET_SCREEN_CENTER_Y,
                                 g_nTournamentEntrantCount,
                                 g_nTournamentEntrantCount - BRACKET_SCREEN_ROOT_OFFSET);
    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szTournamentBracketHeadingFormat,
                              0,
                              BRACKET_SCREEN_HEADING_Y,
                              BRACKET_SCREEN_WIDTH,
                              BRACKET_SCREEN_HEADING_REGION_HEIGHT,
                              FONT_ALIGN_CENTER,
                              BRACKET_SCREEN_FONT_HEIGHT,
                              BRACKET_SCREEN_RGB_WHITE,
                              ResolveLocalizedMenuText(BRACKET_SCREEN_HEADING_TEXT));
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            0,
                            BRACKET_SCREEN_TOP_SEPARATOR_Y,
                            BRACKET_SCREEN_WIDTH,
                            BRACKET_SCREEN_SEPARATOR_HEIGHT,
                            0,
                            0,
                            0,
                            BRACKET_SCREEN_DIM,
                            BRACKET_SCREEN_WHITE,
                            BRACKET_SCREEN_WHITE,
                            BRACKET_SCREEN_DIM);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            0,
                            BRACKET_SCREEN_BOTTOM_SEPARATOR_Y,
                            BRACKET_SCREEN_WIDTH,
                            BRACKET_SCREEN_SEPARATOR_HEIGHT,
                            0,
                            0,
                            0,
                            BRACKET_SCREEN_WHITE,
                            BRACKET_SCREEN_DIM,
                            BRACKET_SCREEN_DIM,
                            BRACKET_SCREEN_WHITE);
    FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
}
