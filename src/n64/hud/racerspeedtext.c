#include "n64/hud/textracehud.h"
#include "n64/runtime/graphicsmemory.h"

#ifndef XG1_RACER_SPEED_TEXT_DEFINITION
#define XG1_RACER_SPEED_TEXT_DEFINITION
#endif

XG1_RACER_SPEED_TEXT_DEFINITION void
DrawRacerSpeedText(RacerPhysicsStateCandidate *racer, s32 x, s32 y) {
    s32 speed;
    char text[TEXT_HUD_BUFFER_CAPACITY];

    if (racer->finishState) {
        speed = racer->cachedHudSpeed;
    } else {
        speed = __builtin_sqrtf(racer->frameDisplacement[0] * racer->frameDisplacement[0] +
                                racer->frameDisplacement[1] * racer->frameDisplacement[1] +
                                racer->frameDisplacement[2] * racer->frameDisplacement[2]) *
                TEXT_HUD_SPEED_SCALE;
        racer->cachedHudSpeed = speed;
    }
    sprintf(text, g_szHudIntegerFormat, speed);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szHudAsciiTextFormat,
                              FONT_ALIGN_RIGHT,
                              TEXT_HUD_FONT_HEIGHT,
                              TEXT_HUD_SPEED_COLOR,
                              x,
                              y,
                              TEXT_HUD_REGION_WIDTH,
                              TEXT_HUD_REGION_HEIGHT,
                              text);
}
