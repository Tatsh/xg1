#include "n64/hud/fullracehud.h"

#ifndef XG1_RACER_POSITION_INDICATOR_DEFINITION
#define XG1_RACER_POSITION_INDICATOR_DEFINITION
#endif

XG1_RACER_POSITION_INDICATOR_DEFINITION void
DrawRacerPositionIndicator(RacerPhysicsStateCandidate *racer, s32 x, s32 y) {
    s32 position;
    s32 suffix;

    if ((u32)(g_sPhysicsRaceConfiguration.mode - RACE_CONFIGURATION_SOLO_LAPS) <
            FULL_HUD_MODE_PAIR_COUNT ||
        g_nFinishDetectionDisabled) {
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
    if (!racer->finishState) {
        position = racer->trackProbe.racePosition;
    } else {
        position = racer->finishPosition;
    }
    DrawPalettedTextureRectangle(
        &g_pRaceHudTextures[position + FULL_HUD_POSITION_TEXTURE_BASE], x, y);
    switch (position) {
    case 1:
        suffix = FULL_HUD_FIRST_SUFFIX_TEXTURE;
        break;
    case 2:
        suffix = FULL_HUD_SECOND_SUFFIX_TEXTURE;
        break;
    case 3:
        suffix = FULL_HUD_THIRD_SUFFIX_TEXTURE;
        break;
    default:
        suffix = FULL_HUD_OTHER_SUFFIX_TEXTURE;
        break;
    }
    DrawPalettedTextureRectangle(
        &g_pRaceHudTextures[suffix], x + FULL_HUD_SUFFIX_X, y + FULL_HUD_SUFFIX_Y);
}
