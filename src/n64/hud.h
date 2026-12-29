#ifndef XG1_HUD_H
#define XG1_HUD_H

#include "n64/drafts/racerphysics.h"

enum {
    HUD_ENERGY_COLOR_COUNT = 32,
    HUD_ENERGY_FONT_HEIGHT = 5,
    HUD_ENERGY_REGION_WIDTH = 2,
    HUD_ENERGY_REGION_HEIGHT = 2,
    HUD_ENERGY_TEXT_CAPACITY = 8
};

/** Palette entries per unit of weapon energy. */
#define HUD_ENERGY_PALETTE_SCALE 0.32

/** @ghidraAddress USA: 0x80109080 */
extern u16 g_awHudHealthEnergyColors[HUD_ENERGY_COLOR_COUNT];

/** @ghidraAddress USA: 0x8009cb78 */
extern const char g_szHudIntegerFormat[];

/** @ghidraAddress USA: 0x8009cb90 */
extern const char g_szHudEnergyTextFormat[];

/** @ghidraAddress USA: 0x8009cb98 */
extern const char g_szHudEnergyLabel[];

/** @ghidraAddress USA: 0x800c1a18 */
void DrawRacerWeaponEnergyText(RacerPhysicsStateCandidate *racer, s32 x, s32 y);

#endif
