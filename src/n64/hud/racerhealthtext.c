#include "n64/hud/textracehud.h"
#include "n64/runtime/graphicsmemory.h"

void DrawRacerHealthText(RacerPhysicsStateCandidate *racer, s32 x, s32 y) {
    s32 health;
    s32 paletteIndex;
    u16 packed;
    u32 red, blue, color;
    char text[TEXT_HUD_BUFFER_CAPACITY];

    if (racer->finishState) {
        health = racer->cachedHudHealth;
    } else {
        health = (s32)racer->health;
        racer->cachedHudHealth = health;
    }
    paletteIndex = health * g_dHudHealthPaletteScale;
    if (paletteIndex >= HUD_ENERGY_COLOR_COUNT) {
        paletteIndex = HUD_ENERGY_COLOR_COUNT - 1;
    }
    packed = g_awHudHealthEnergyColors[paletteIndex];
    red = packed >> 11;
    blue = packed << 2;
    color = (red << 3) | ((packed << 5) & 0xf800) | ((blue & 0xf8) << 16) | FONT_OPAQUE_ALPHA;
    sprintf(text, g_szHudIntegerFormat, health);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szHudAsciiTextFormat,
                              FONT_ALIGN_LEFT,
                              TEXT_HUD_FONT_HEIGHT,
                              color,
                              x,
                              y,
                              TEXT_HUD_REGION_WIDTH,
                              TEXT_HUD_REGION_HEIGHT,
                              g_szHudHealthLabel);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szHudAsciiTextFormat,
                              FONT_ALIGN_LEFT,
                              TEXT_HUD_FONT_HEIGHT,
                              color,
                              x + TEXT_HUD_HEALTH_VALUE_X_OFFSET,
                              y,
                              TEXT_HUD_REGION_WIDTH,
                              TEXT_HUD_REGION_HEIGHT,
                              text);
}
