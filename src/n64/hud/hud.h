#ifndef XG1_HUD_H
#define XG1_HUD_H

/**
 * @file
 * Weapon-energy text of the compact race HUD, with the shared health and energy gradient and
 * the font strings it formats.
 */

#include "n64/race/racerphysics.h"

/** Gradient size and styled-text layout of the weapon-energy text. */
enum {
    HUD_ENERGY_COLOR_COUNT = 32,  /*!< Entries in the shared health and energy gradient. */
    HUD_ENERGY_FONT_HEIGHT = 5,   /*!< Styled-text font height of the energy text. */
    HUD_ENERGY_REGION_WIDTH = 2,  /*!< Styled-text region width argument. */
    HUD_ENERGY_REGION_HEIGHT = 2, /*!< Styled-text region height argument. */
    HUD_ENERGY_TEXT_CAPACITY = 8  /*!< Bytes of the stack buffer for the formatted energy. */
};

/** Palette entries per unit of weapon energy. */
#define HUD_ENERGY_PALETTE_SCALE 0.32

/**
 * RGBA5551 gradient that colours the health and weapon-energy gauges and texts. Callers index it
 * with the value times 0.32, clamped to the last entry.
 *
 * @ghidraAddress USA: 0x80109080
 */
extern u16 g_awHudHealthEnergyColors[HUD_ENERGY_COLOR_COUNT];

/**
 * The `sprintf` format `%%d` for the health, speed, and energy values.
 *
 * @ghidraAddress USA: 0x8009cb78
 */
extern const char g_szHudIntegerFormat[];

/**
 * Styled-text command string `/mzcraa` that draws the energy label and then the energy value.
 *
 * @ghidraAddress USA: 0x8009cb90
 */
extern const char g_szHudEnergyTextFormat[];

/**
 * Energy label `w ` drawn before the numeric weapon energy.
 *
 * @ghidraAddress USA: 0x8009cb98
 */
extern const char g_szHudEnergyLabel[];

/**
 * Draw the racer's weapon energy as a label and a signed decimal value. The colour is the
 * gradient entry for the truncated energy times 0.32, clamped to the last entry, converted to
 * the font colour with full opacity.
 *
 * @param racer Readable racer whose weapon energy is drawn.
 * @param x Horizontal text position in screen pixels.
 * @param y Vertical text position in screen pixels.
 * @pre Font rendering has begun and graphics command storage is available.
 * @ghidraAddress USA: 0x800c1a18
 */
void DrawRacerWeaponEnergyText(RacerPhysicsStateCandidate *racer, s32 x, s32 y);

#endif
