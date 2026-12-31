#include "n64/hud/elapsedlaptext.h"

#include "n64/hud/elapsedlaptime.h"
#include "n64/hud/textracehud.h"
#include "n64/runtime/graphicsmemory.h"

enum { LAP_TEXT_BUFFER_CAPACITY = 64, LAP_TEXT_LENGTH = 7, LAP_TEXT_X_OFFSET = 6 };

#define LAP_TEXT_WHITE 0xffffffffU

void DrawRacerElapsedLapTimeText(RacerPhysicsStateCandidate *racer, s32 x, s32 y) {
    char text[LAP_TEXT_BUFFER_CAPACITY];
    s32 ticks;
    s32 minutes;
    s32 component;

    if (g_nFinishDetectionDisabled) {
        return;
    }
    ticks = 0;
    if (racer->lastLapStartTick != LAP_CLOCK_UNSTARTED) {
        if (racer->finishState) {
            ticks = racer->finishLapTicks;
        } else {
            ticks = g_nSimulationTick - racer->lastLapStartTick;
        }
    }
    text[LAP_TEXT_LENGTH] = 0;
    component = ticks / LAP_CLOCK_TICKS_PER_MINUTE;
    text[0] = component % LAP_CLOCK_DECIMAL_BASE + '0';
    minutes = component;
    component = (ticks - minutes * LAP_CLOCK_TICKS_PER_MINUTE) / LAP_CLOCK_TICKS_PER_SECOND;
    text[1] = ':';
    text[2] = component / LAP_CLOCK_DECIMAL_BASE + '0';
    text[3] = component % LAP_CLOCK_DECIMAL_BASE + '0';
    text[4] = ':';
    component = (ticks - minutes * LAP_CLOCK_TICKS_PER_MINUTE) % LAP_CLOCK_TICKS_PER_SECOND *
                LAP_CLOCK_HUNDREDTHS_PER_SECOND / LAP_CLOCK_TICKS_PER_SECOND;
    text[5] = component / LAP_CLOCK_DECIMAL_BASE + '0';
    text[6] = component % LAP_CLOCK_DECIMAL_BASE + '0';
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szHudAsciiTextFormat,
                              FONT_ALIGN_LEFT,
                              TEXT_HUD_FONT_HEIGHT,
                              LAP_TEXT_WHITE,
                              x + LAP_TEXT_X_OFFSET,
                              y,
                              TEXT_HUD_REGION_WIDTH,
                              TEXT_HUD_REGION_HEIGHT,
                              text);
}
