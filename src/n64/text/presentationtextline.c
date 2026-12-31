#include "n64/results/presentation.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

enum {
    PRESENTATION_TEXT_X = 32,
    PRESENTATION_TEXT_FIRST_Y = 32,
    PRESENTATION_TEXT_LINE_HEIGHT = 12,
    PRESENTATION_TEXT_REGION_WIDTH = 320,
    PRESENTATION_TEXT_REGION_HEIGHT = 240,
    PRESENTATION_TEXT_FONT_HEIGHT = 5
};

#define PRESENTATION_TEXT_WHITE 0x00ffffffU

void DrawScenePresentationTextLine(const char *text, s32 line) {
    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szScenePresentationTextLineFormat,
                              PRESENTATION_TEXT_X,
                              PRESENTATION_TEXT_FIRST_Y + line * PRESENTATION_TEXT_LINE_HEIGHT,
                              PRESENTATION_TEXT_REGION_WIDTH,
                              PRESENTATION_TEXT_REGION_HEIGHT,
                              PRESENTATION_TEXT_FONT_HEIGHT,
                              PRESENTATION_TEXT_WHITE,
                              text);
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
}
