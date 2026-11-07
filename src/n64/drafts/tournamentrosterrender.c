#include "n64/drafts/tournamentresults.h"
#include "n64/drafts/tournamentroster.h"

enum {
    ROSTER_FONT_HEIGHT = 16,
    ROSTER_SCREEN_WIDTH = 320,
    ROSTER_HEADING_Y = 32,
    ROSTER_MAIN_HEADING = 0x59,
    ROSTER_DELETE_HEADING = 0x5a,
    ROSTER_RENAME_HEADING = 0x5d,
    ROSTER_TEXT_BASE_BRIGHTNESS = 192,
    ROSTER_LIST_RED = 224,
    ROSTER_LIST_GREEN = 240,
    ROSTER_LIST_BLUE = 255,
    ROSTER_TEXT_BASE_OPACITY = 85,
    ROSTER_CHANNEL_MAX = 255,
    ROSTER_HEADING_REGION_HEIGHT = 1,
    ROSTER_TOP_SEPARATOR_Y = 40,
    ROSTER_BOTTOM_SEPARATOR_Y = 220,
    ROSTER_SEPARATOR_HEIGHT = 2,
    ROSTER_LEFT_PANEL_X = 20,
    ROSTER_RIGHT_PANEL_X = 220,
    ROSTER_PANEL_TOP = 51,
    ROSTER_PANEL_BOTTOM = 212,
    ROSTER_PANEL_WIDTH = 80,
    ROSTER_PANEL_HEIGHT = 160,
    ROSTER_BORDER_WIDTH = 1
};

#define ROSTER_TEXT_GRAY 0x00c0c0c0U
#define ROSTER_LIST_COLOR 0xfffff0e0U
#define ROSTER_SEPARATOR_DIM 0x20404040U
#define ROSTER_WHITE 0xffffffffU
#define ROSTER_RGB_WHITE 0x00ffffffU
#define ROSTER_BORDER_LIGHT 0x80ffffffU
#define ROSTER_BORDER_DARK 0x80000000U

void RenderTournamentRosterScreen(void *context) {
    s32 brightness, blue, red, green;
    s32 visibility;
    s32 opacity;

    DrawAnimatedMenuBackground(0, 0, 0, ROSTER_CHANNEL_MAX);
    RenderTournamentBracketBackgroundModel();
    visibility = g_nTournamentRosterMainVisibility;
    brightness = ROSTER_TEXT_BASE_BRIGHTNESS + visibility / 4;
    if (brightness > ROSTER_CHANNEL_MAX) {
        brightness = ROSTER_CHANNEL_MAX;
    }
    blue = ROSTER_TEXT_BASE_BRIGHTNESS - visibility * 3 / 4;
    g_dwMenuWidgetDefaultTextColorRgb = ROSTER_TEXT_GRAY;
    g_dwMenuWidgetSecondaryTextColorRgb =
        brightness | (brightness << 8) | (blue << 16) | FONT_OPAQUE_ALPHA;
    g_nMenuWidgetFontPixelHeight = ROSTER_FONT_HEIGHT;
    g_nMenuWidgetTextOpacity = ROSTER_TEXT_BASE_OPACITY + visibility * 2 / 3;
    RenderMenuEntryLayers(g_adTournamentRosterMenuEntries, context);

    visibility = g_nTournamentRosterListVisibility;
    if (g_adTournamentRosterEntrantEntries == g_adTournamentRosterMenuEntries) {
        brightness = ROSTER_TEXT_BASE_BRIGHTNESS + visibility / 4;
        if (brightness > ROSTER_CHANNEL_MAX) {
            brightness = ROSTER_CHANNEL_MAX;
        }
        blue = ROSTER_TEXT_BASE_BRIGHTNESS - visibility * 3 / 4;
        g_dwMenuWidgetDefaultTextColorRgb = ROSTER_TEXT_GRAY;
        g_dwMenuWidgetSecondaryTextColorRgb =
            brightness | (brightness << 8) | (blue << 16) | FONT_OPAQUE_ALPHA;
    } else {
        red = ROSTER_LIST_RED + visibility * (ROSTER_CHANNEL_MAX - ROSTER_LIST_RED) /
                                    TOURNAMENT_ROSTER_VISIBILITY_FULL;
        green = ROSTER_LIST_GREEN + visibility * (ROSTER_CHANNEL_MAX - ROSTER_LIST_GREEN) /
                                        TOURNAMENT_ROSTER_VISIBILITY_FULL;
        blue =
            ROSTER_LIST_BLUE - visibility * ROSTER_CHANNEL_MAX / TOURNAMENT_ROSTER_VISIBILITY_FULL;
        g_dwMenuWidgetDefaultTextColorRgb = ROSTER_LIST_COLOR;
        g_dwMenuWidgetSecondaryTextColorRgb = red | (green << 8) | (blue << 16) | FONT_OPAQUE_ALPHA;
    }
    g_nMenuWidgetFontPixelHeight = ROSTER_FONT_HEIGHT;
    g_nMenuWidgetTextOpacity = ROSTER_TEXT_BASE_OPACITY + visibility * 2 / 3;
    RenderMenuEntryLayers(g_adTournamentRosterEntrantEntries, context);

    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szTournamentRosterHeadingStyle,
                              0,
                              ROSTER_HEADING_Y,
                              ROSTER_SCREEN_WIDTH,
                              ROSTER_HEADING_REGION_HEIGHT,
                              FONT_ALIGN_CENTER,
                              ROSTER_FONT_HEIGHT,
                              ROSTER_RGB_WHITE);
    if (g_nTournamentRosterMainVisibility > 0) {
        const u16 *heading;
        heading = ResolveLocalizedMenuText(ROSTER_MAIN_HEADING);
        opacity = g_nTournamentRosterMainVisibility;
        if (opacity > ROSTER_CHANNEL_MAX) {
            opacity = ROSTER_CHANNEL_MAX;
        }
        RenderFormattedStyledText(
            &g_pGraphicsCommandWriteCursor, g_szTournamentRosterHeadingFormat, opacity, heading);
    }
    if (g_nTournamentRosterListVisibility > 0) {
        const u16 *heading;
        heading = ResolveLocalizedMenuText(g_nTournamentRosterLastEditAction ==
                                                   TOURNAMENT_ROSTER_EDIT_DELETE_PLAYER ?
                                               ROSTER_DELETE_HEADING :
                                               ROSTER_RENAME_HEADING);
        opacity = g_nTournamentRosterListVisibility;
        if (opacity > ROSTER_CHANNEL_MAX) {
            opacity = ROSTER_CHANNEL_MAX;
        }
        RenderFormattedStyledText(
            &g_pGraphicsCommandWriteCursor, g_szTournamentRosterHeadingFormat, opacity, heading);
    }
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            0,
                            ROSTER_TOP_SEPARATOR_Y,
                            ROSTER_SCREEN_WIDTH,
                            ROSTER_SEPARATOR_HEIGHT,
                            0,
                            0,
                            0,
                            ROSTER_SEPARATOR_DIM,
                            ROSTER_WHITE,
                            ROSTER_WHITE,
                            ROSTER_SEPARATOR_DIM);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            0,
                            ROSTER_BOTTOM_SEPARATOR_Y,
                            ROSTER_SCREEN_WIDTH,
                            ROSTER_SEPARATOR_HEIGHT,
                            0,
                            0,
                            0,
                            ROSTER_WHITE,
                            ROSTER_SEPARATOR_DIM,
                            ROSTER_SEPARATOR_DIM,
                            ROSTER_WHITE);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            ROSTER_LEFT_PANEL_X,
                            ROSTER_PANEL_TOP + ROSTER_BORDER_WIDTH,
                            ROSTER_BORDER_WIDTH,
                            ROSTER_PANEL_HEIGHT + ROSTER_BORDER_WIDTH,
                            0,
                            0,
                            0,
                            ROSTER_BORDER_LIGHT,
                            ROSTER_BORDER_LIGHT,
                            ROSTER_BORDER_LIGHT,
                            ROSTER_BORDER_LIGHT);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            ROSTER_LEFT_PANEL_X,
                            ROSTER_PANEL_TOP,
                            ROSTER_PANEL_WIDTH,
                            ROSTER_BORDER_WIDTH,
                            0,
                            0,
                            0,
                            ROSTER_BORDER_LIGHT,
                            ROSTER_BORDER_LIGHT,
                            ROSTER_BORDER_LIGHT,
                            ROSTER_BORDER_LIGHT);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            ROSTER_LEFT_PANEL_X + ROSTER_PANEL_WIDTH,
                            ROSTER_PANEL_TOP + ROSTER_BORDER_WIDTH,
                            ROSTER_BORDER_WIDTH,
                            ROSTER_PANEL_HEIGHT + ROSTER_BORDER_WIDTH,
                            0,
                            0,
                            0,
                            ROSTER_BORDER_DARK,
                            ROSTER_BORDER_DARK,
                            ROSTER_BORDER_DARK,
                            ROSTER_BORDER_DARK);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            ROSTER_LEFT_PANEL_X,
                            ROSTER_PANEL_BOTTOM,
                            ROSTER_PANEL_WIDTH + ROSTER_BORDER_WIDTH,
                            ROSTER_BORDER_WIDTH,
                            0,
                            0,
                            0,
                            ROSTER_BORDER_DARK,
                            ROSTER_BORDER_DARK,
                            ROSTER_BORDER_DARK,
                            ROSTER_BORDER_DARK);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            ROSTER_RIGHT_PANEL_X,
                            ROSTER_PANEL_TOP + ROSTER_BORDER_WIDTH,
                            ROSTER_BORDER_WIDTH,
                            ROSTER_PANEL_HEIGHT + ROSTER_BORDER_WIDTH,
                            0,
                            0,
                            0,
                            ROSTER_BORDER_LIGHT,
                            ROSTER_BORDER_LIGHT,
                            ROSTER_BORDER_LIGHT,
                            ROSTER_BORDER_LIGHT);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            ROSTER_RIGHT_PANEL_X,
                            ROSTER_PANEL_TOP,
                            ROSTER_PANEL_WIDTH,
                            ROSTER_BORDER_WIDTH,
                            0,
                            0,
                            0,
                            ROSTER_BORDER_LIGHT,
                            ROSTER_BORDER_LIGHT,
                            ROSTER_BORDER_LIGHT,
                            ROSTER_BORDER_LIGHT);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            ROSTER_RIGHT_PANEL_X + ROSTER_PANEL_WIDTH,
                            ROSTER_PANEL_TOP + ROSTER_BORDER_WIDTH,
                            ROSTER_BORDER_WIDTH,
                            ROSTER_PANEL_HEIGHT + ROSTER_BORDER_WIDTH,
                            0,
                            0,
                            0,
                            ROSTER_BORDER_DARK,
                            ROSTER_BORDER_DARK,
                            ROSTER_BORDER_DARK,
                            ROSTER_BORDER_DARK);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            ROSTER_RIGHT_PANEL_X,
                            ROSTER_PANEL_BOTTOM,
                            ROSTER_PANEL_WIDTH + ROSTER_BORDER_WIDTH,
                            ROSTER_BORDER_WIDTH,
                            0,
                            0,
                            0,
                            ROSTER_BORDER_DARK,
                            ROSTER_BORDER_DARK,
                            ROSTER_BORDER_DARK,
                            ROSTER_BORDER_DARK);
    FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
}
