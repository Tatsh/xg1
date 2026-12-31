#include "n64/hud/textracehud.h"
#include "n64/race/raceinterface.h"
#include "n64/runtime/graphicsmemory.h"

enum {
    VIEWPORT_MESSAGE_LEFT_INSET = 16,
    VIEWPORT_MESSAGE_RIGHT_LIMIT = 304,
    VIEWPORT_MESSAGE_TOP_INSET = 12,
    VIEWPORT_MESSAGE_BOTTOM_LIMIT = 228,
    VIEWPORT_MESSAGE_FONT_HEIGHT = 16,
    VIEWPORT_MESSAGE_REGION_EXTENT = 1
};

#define VIEWPORT_MESSAGE_WHITE 0x00ffffffU

#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
#define FONT_ARGUMENT(list) __asm__("" : "=r"(fontList) : "0"(list))
#else
#define FONT_ARGUMENT(list) fontList = (list)
#endif

void RenderCenteredViewportMessage(RaceViewportRectangleCandidate *viewport) {
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
    register s32 left __asm__("$17");
    register s32 top __asm__("$16");
    register Gfx **fontList __asm__("$4");
#else
    s32 left;
    s32 top;
    Gfx **fontList;
#endif
    s32 right;
    s32 bottom;
    Gfx *command;
    Gfx **displayList;
    u32 colour;

    left = viewport->left;
    if (left < VIEWPORT_MESSAGE_LEFT_INSET) {
        left = VIEWPORT_MESSAGE_LEFT_INSET;
    }
    right = viewport->left + viewport->width;
    if (right > VIEWPORT_MESSAGE_RIGHT_LIMIT) {
        right = VIEWPORT_MESSAGE_RIGHT_LIMIT;
    }
    top = viewport->top;
    if (top < VIEWPORT_MESSAGE_TOP_INSET) {
        top = VIEWPORT_MESSAGE_TOP_INSET;
    }
    bottom = viewport->top + viewport->height;
    if (bottom > VIEWPORT_MESSAGE_BOTTOM_LIMIT) {
        bottom = VIEWPORT_MESSAGE_BOTTOM_LIMIT;
    }
    displayList = &g_pGraphicsCommandWriteCursor;
    command = *displayList;
    FONT_ARGUMENT(displayList);
    left += right;
    top += bottom;
    ++*displayList;
    gSPDisplayList(command, g_adTextRaceHudRenderState);
    left /= 2;
    top /= 2;
    BeginFontRendering(fontList);
    SetFontBatchingEnabled(0);
    colour = VIEWPORT_MESSAGE_WHITE;
    FONT_ARGUMENT(displayList);
    RenderFormattedStyledText(fontList,
                              g_szHudGameOverTextFormat,
                              FONT_ALIGN_CENTER,
                              VIEWPORT_MESSAGE_FONT_HEIGHT,
                              colour,
                              left,
                              top,
                              VIEWPORT_MESSAGE_REGION_EXTENT,
                              VIEWPORT_MESSAGE_REGION_EXTENT,
                              g_awRaceGameOverText);
    EndFontRendering(displayList);
}
