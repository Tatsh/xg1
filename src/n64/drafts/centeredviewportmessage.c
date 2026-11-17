#include "n64/drafts/raceinterface.h"
#include "n64/drafts/textracehud.h"
#include "n64/graphicsmemory.h"

enum {
    VIEWPORT_MESSAGE_LEFT_INSET = 16,
    VIEWPORT_MESSAGE_RIGHT_LIMIT = 304,
    VIEWPORT_MESSAGE_TOP_INSET = 12,
    VIEWPORT_MESSAGE_BOTTOM_LIMIT = 228,
    VIEWPORT_MESSAGE_FONT_HEIGHT = 16,
    VIEWPORT_MESSAGE_REGION_EXTENT = 1
};

#define VIEWPORT_MESSAGE_WHITE 0x00ffffffU

void RenderCenteredViewportMessage(RaceViewportRectangleCandidate *viewport) {
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    Gfx *command;
    Gfx **displayList;

    displayList = &g_pGraphicsCommandWriteCursor;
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
    command = (*displayList)++;
    top += bottom;
    left += right;
    gSPDisplayList(command, g_adTextRaceHudRenderState);
    left /= 2;
    top /= 2;
    BeginFontRendering(displayList);
    SetFontBatchingEnabled(0);
    RenderFormattedStyledText(displayList,
                              g_szHudGameOverTextFormat,
                              FONT_ALIGN_CENTER,
                              VIEWPORT_MESSAGE_FONT_HEIGHT,
                              VIEWPORT_MESSAGE_WHITE,
                              left,
                              top,
                              VIEWPORT_MESSAGE_REGION_EXTENT,
                              VIEWPORT_MESSAGE_REGION_EXTENT,
                              g_awRaceGameOverText);
    EndFontRendering(displayList);
}
