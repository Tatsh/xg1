#include "n64/hud/fullracehud.h"
#include "n64/hud/raceprogressstrip.h"
#include "n64/results/finishranking.h"

#ifndef XG1_RACER_LAP_INDICATOR_DEFINITION
#define XG1_RACER_LAP_INDICATOR_DEFINITION
#endif

XG1_RACER_LAP_INDICATOR_DEFINITION void
DrawRacerLapIndicator(RacerPhysicsStateCandidate *racer, s32 x, s32 y) {
    s32 lap;

    if (g_nFinishDetectionDisabled) {
        return;
    }
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRaceHudTextureSetup);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                    0,
                    0,
                    FULL_HUD_COLOR_MAXIMUM,
                    FULL_HUD_COLOR_MAXIMUM,
                    FULL_HUD_COLOR_MAXIMUM,
                    FULL_HUD_COLOR_MAXIMUM);
    lap = (s16)(racer->trackProbe.path.progress >> 16);
    lap -= lap != 0;
    if (lap >= g_nRaceLapCount) {
        lap = g_nRaceLapCount - 1;
    }
    DrawPalettedTextureRectangle(&g_pRaceHudTextures[FULL_HUD_LAP_TEXTURE_BASE + lap], x, y);
}
