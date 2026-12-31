#include "n64/hud/hud.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"
#include "printf.h"

#ifndef XG1_RACER_WEAPON_ENERGY_TEXT_DEFINITION
#define XG1_RACER_WEAPON_ENERGY_TEXT_DEFINITION
#endif

XG1_RACER_WEAPON_ENERGY_TEXT_DEFINITION void
DrawRacerWeaponEnergyText(RacerPhysicsStateCandidate *racer, s32 x, s32 y) {
    s32 energy = (s32)racer->weaponEnergy;
    s32 index = energy * HUD_ENERGY_PALETTE_SCALE;
    u16 packed;
    u32 red, blue, color;
    char text[HUD_ENERGY_TEXT_CAPACITY];

    if (index >= HUD_ENERGY_COLOR_COUNT) {
        index = HUD_ENERGY_COLOR_COUNT - 1;
    }
    packed = g_awHudHealthEnergyColors[index];
    red = packed >> 11;
    blue = packed << 2;
    color = (red << 3) | ((packed << 5) & 0xf800) | ((blue & 0xf8) << 16) | FONT_OPAQUE_ALPHA;
    sprintf(text, g_szHudIntegerFormat, energy);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szHudEnergyTextFormat,
                              FONT_ALIGN_LEFT,
                              HUD_ENERGY_FONT_HEIGHT,
                              color,
                              x,
                              y,
                              HUD_ENERGY_REGION_WIDTH,
                              HUD_ENERGY_REGION_HEIGHT,
                              g_szHudEnergyLabel,
                              text);
}
