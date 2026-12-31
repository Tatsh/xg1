#include "n64/hud/textracehud.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

#ifndef XG1_RACER_PICKUP_COUNT_TEXT_DEFINITION
#define XG1_RACER_PICKUP_COUNT_TEXT_DEFINITION
#endif

XG1_RACER_PICKUP_COUNT_TEXT_DEFINITION void
DrawRacerPickupCountText(RacerPhysicsStateCandidate *racer, s32 x, s32 y) {
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szHudBoostTextFormat,
                              FONT_ALIGN_LEFT,
                              TEXT_HUD_FONT_HEIGHT,
                              TEXT_HUD_BOOST_COLOR,
                              x,
                              y,
                              TEXT_HUD_REGION_WIDTH,
                              TEXT_HUD_REGION_HEIGHT,
                              g_szHudBoostLabel,
                              racer->boostTimerCount);
}
