#include "n64/hud/textracehud.h"
#include "n64/race/racerphysics.h"
#include "n64/results/finishranking.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

#ifndef XG1_RACER_LAP_TEXT_DEFINITION
#define XG1_RACER_LAP_TEXT_DEFINITION
#endif

XG1_RACER_LAP_TEXT_DEFINITION void
DrawRacerLapText(RacerPhysicsStateCandidate *racer, s32 x, s32 y) {
    s32 lap;

    if (g_nFinishDetectionDisabled) {
        return;
    }
    lap = (s16)(racer->trackProbe.path.progress >> 16);
    lap -= lap != 0;
    if (lap >= g_nRaceLapCount) {
        lap = g_nRaceLapCount - 1;
    }
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szHudLapTextFormat,
                              FONT_ALIGN_RIGHT,
                              TEXT_HUD_FONT_HEIGHT,
                              TEXT_HUD_LAP_COLOR,
                              x,
                              y,
                              TEXT_HUD_REGION_WIDTH,
                              TEXT_HUD_REGION_HEIGHT,
                              lap + 1,
                              g_szHudLapTotalLabel);
}
