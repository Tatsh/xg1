#include "n64/frontend/frontendstartup.h"
#include "n64/resource/localization.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

enum {
    STARTUP_MESSAGE_TEXT_ID = 0x79,
    STARTUP_MESSAGE_FONT_HEIGHT = 12,
    STARTUP_MESSAGE_CHARACTER_SPACING = -1,
    STARTUP_MESSAGE_LINE_SPACING = 15,
    STARTUP_MESSAGE_REGION_X = 0,
    STARTUP_MESSAGE_REGION_Y = 36,
    STARTUP_MESSAGE_REGION_WIDTH = 320,
    STARTUP_MESSAGE_REGION_HEIGHT = 240
};

#define STARTUP_MESSAGE_TEXT_RGB 0x00FFFFFFU
#define STARTUP_MESSAGE_SECONDARY_RGB 0x00808080U

void RenderFrontendStartupMessage(void) {
    Gfx **displayList = &g_pGraphicsCommandWriteCursor;

    BeginFontRendering(displayList);
    SetFontQuadRenderMode(displayList, 0);
    RenderFormattedStyledText(displayList,
                              g_szFrontendStartupMessageFormat,
                              FONT_ALIGN_CENTER,
                              STARTUP_MESSAGE_FONT_HEIGHT,
                              STARTUP_MESSAGE_CHARACTER_SPACING,
                              STARTUP_MESSAGE_LINE_SPACING,
                              STARTUP_MESSAGE_TEXT_RGB,
                              STARTUP_MESSAGE_SECONDARY_RGB,
                              STARTUP_MESSAGE_REGION_X,
                              STARTUP_MESSAGE_REGION_Y,
                              STARTUP_MESSAGE_REGION_WIDTH,
                              STARTUP_MESSAGE_REGION_HEIGHT,
                              ResolveLocalizedMenuText(STARTUP_MESSAGE_TEXT_ID));
    EndFontRendering(displayList);
}
