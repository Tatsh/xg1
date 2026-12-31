#include "n64/hud/elapsedlaptime.h"

#include "n64/hud/fullracehud.h"

void DrawRacerElapsedLapTime(RacerPhysicsStateCandidate *racer, s32 x, s32 y) {
    s32 ticks;
    s32 minutes;
    s32 component;

    if (g_nFinishDetectionDisabled) {
        return;
    }
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRaceHudTextureSetup);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                    0,
                    0,
                    LAP_CLOCK_OPAQUE_COMPONENT,
                    LAP_CLOCK_OPAQUE_COMPONENT,
                    LAP_CLOCK_OPAQUE_COMPONENT,
                    LAP_CLOCK_OPAQUE_COMPONENT);
    ticks = 0;
    if (racer->lastLapStartTick != LAP_CLOCK_UNSTARTED) {
        if (racer->finishState) {
            ticks = racer->finishLapTicks;
        } else {
            ticks = g_nSimulationTick - racer->lastLapStartTick;
        }
    }
    if (ticks > LAP_CLOCK_MAX_TICKS) {
        ticks = LAP_CLOCK_MAX_TICKS;
    }
    component = ticks / LAP_CLOCK_TICKS_PER_MINUTE;
    DrawPalettedTextureRectangle(
        &g_pRaceHudTextures[LAP_CLOCK_DIGIT_TEXTURE + component % LAP_CLOCK_DECIMAL_BASE],
        x + LAP_CLOCK_MINUTE_X,
        y);
    DrawPalettedTextureRectangle(
        &g_pRaceHudTextures[LAP_CLOCK_SEPARATOR_TEXTURE], x + LAP_CLOCK_FIRST_SEPARATOR_X, y);
    minutes = component;
    component = (ticks - component * LAP_CLOCK_TICKS_PER_MINUTE) / LAP_CLOCK_TICKS_PER_SECOND;
    DrawPalettedTextureRectangle(
        &g_pRaceHudTextures[LAP_CLOCK_DIGIT_TEXTURE + component / LAP_CLOCK_DECIMAL_BASE],
        x + LAP_CLOCK_SECONDS_TENS_X,
        y);
    DrawPalettedTextureRectangle(
        &g_pRaceHudTextures[LAP_CLOCK_DIGIT_TEXTURE + component % LAP_CLOCK_DECIMAL_BASE],
        x + LAP_CLOCK_SECONDS_ONES_X,
        y);
    DrawPalettedTextureRectangle(
        &g_pRaceHudTextures[LAP_CLOCK_SEPARATOR_TEXTURE], x + LAP_CLOCK_SECOND_SEPARATOR_X, y);
    component = (ticks - minutes * LAP_CLOCK_TICKS_PER_MINUTE) % LAP_CLOCK_TICKS_PER_SECOND *
                LAP_CLOCK_HUNDREDTHS_PER_SECOND / LAP_CLOCK_TICKS_PER_SECOND;
    DrawPalettedTextureRectangle(
        &g_pRaceHudTextures[LAP_CLOCK_DIGIT_TEXTURE + component / LAP_CLOCK_DECIMAL_BASE],
        x + LAP_CLOCK_HUNDREDTHS_TENS_X,
        y);
    DrawPalettedTextureRectangle(
        &g_pRaceHudTextures[LAP_CLOCK_DIGIT_TEXTURE + component % LAP_CLOCK_DECIMAL_BASE],
        x + LAP_CLOCK_HUNDREDTHS_ONES_X,
        y);
}
