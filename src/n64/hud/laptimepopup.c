#include "n64/hud/laptimepopup.h"

#include "n64/hud/elapsedlaptime.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

enum {
    LAP_POPUP_TEXT_CAPACITY = 9,
    LAP_POPUP_RECORD_BLINK_BIT = 4,
    LAP_POPUP_MAX_OPACITY = 255,
    LAP_POPUP_X_OFFSET = 10,
    LAP_POPUP_REGION_SIZE = 20
};

#define LAP_POPUP_COLOR_YELLOW 0xff00ffffU
#define LAP_POPUP_COLOR_WHITE 0xffffffffU

void DrawRacerLapTimePopup(RacerPhysicsStateCandidate *racer, s32 x, s32 y, s32 fontHeight) {
    char text[LAP_POPUP_TEXT_CAPACITY];
    s32 ticks;
    s32 minutes;
    s32 component;
    s32 opacity;
    u32 color;

    if (racer->lapNotificationFrames) {
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        SetFontBatchingEnabled(0);
        opacity = (s32)(racer->lapNotificationFrames * g_dLapTimePopupFadeScale);
        color = racer->recordNotificationFrames & LAP_POPUP_RECORD_BLINK_BIT ?
                    LAP_POPUP_COLOR_WHITE :
                    LAP_POPUP_COLOR_YELLOW;
        if (opacity > LAP_POPUP_MAX_OPACITY) {
            opacity = LAP_POPUP_MAX_OPACITY;
        }
        ticks = racer->lastLapTicks;
        component = ticks / LAP_CLOCK_TICKS_PER_MINUTE;
        text[0] = component / LAP_CLOCK_DECIMAL_BASE + '0';
        text[1] = component % LAP_CLOCK_DECIMAL_BASE + '0';
        minutes = component;
        component = (ticks - minutes * LAP_CLOCK_TICKS_PER_MINUTE) / LAP_CLOCK_TICKS_PER_SECOND;
        text[2] = ':';
        text[3] = component / LAP_CLOCK_DECIMAL_BASE + '0';
        text[4] = component % LAP_CLOCK_DECIMAL_BASE + '0';
        text[5] = ':';
        component = (ticks - minutes * LAP_CLOCK_TICKS_PER_MINUTE) % LAP_CLOCK_TICKS_PER_SECOND *
                    LAP_CLOCK_HUNDREDTHS_PER_SECOND / LAP_CLOCK_TICKS_PER_SECOND;
        text[6] = component / LAP_CLOCK_DECIMAL_BASE + '0';
        text[7] = component % LAP_CLOCK_DECIMAL_BASE + '0';
        text[LAP_POPUP_TEXT_CAPACITY - 1] = 0;
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szLapTimePopupFormat,
                                  FONT_ALIGN_CENTER,
                                  fontHeight,
                                  color,
                                  opacity,
                                  x - LAP_POPUP_X_OFFSET,
                                  y,
                                  LAP_POPUP_REGION_SIZE,
                                  LAP_POPUP_REGION_SIZE,
                                  text);
        EndFontRendering(&g_pGraphicsCommandWriteCursor);
        racer->lapNotificationFrames = (s32)((u32)racer->lapNotificationFrames - 1U);
    }
}
