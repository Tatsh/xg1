#include "n64/hud/textracehud.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

#ifndef XG1_RACER_SCORE_TEXT_DEFINITION
#define XG1_RACER_SCORE_TEXT_DEFINITION
#endif

XG1_RACER_SCORE_TEXT_DEFINITION void
DrawRacerScoreText(RacerPhysicsStateCandidate *racer, s32 x, s32 y) {
    char text[TEXT_HUD_BUFFER_CAPACITY];

    if (g_nFinishDetectionDisabled) {
        return;
    }
    sprintf(text, g_szHudScoreFormat, racer->score);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szHudAsciiTextFormat,
                              FONT_ALIGN_RIGHT,
                              TEXT_HUD_FONT_HEIGHT,
                              TEXT_HUD_SCORE_COLOR,
                              x,
                              y,
                              TEXT_HUD_REGION_WIDTH,
                              TEXT_HUD_REGION_HEIGHT,
                              text);
}
