#ifndef XG1_N64_ENERGYGAUGE_H
#define XG1_N64_ENERGYGAUGE_H

/**
 * @file
 * The weapon-energy gauge of the graphical race HUDs and its per-viewport palette banks.
 */

#include "n64/hud/healthgauge.h"

/** Weapon-energy atlas selection and complete palette dimensions. */
enum {
    ENERGY_GAUGE_TEXTURE = 5,   /*!< CI8 descriptor at atlas offset 0x50. */
    ENERGY_GAUGE_VIEWPORTS = 4, /*!< Viewport slots ending before the selection-exit global. */
    ENERGY_GAUGE_PALETTE_COLORS = 32,       /*!< RGBA5551 entries replaced for every draw. */
    ENERGY_GAUGE_PALETTE_SLICE_COLORS = 16, /*!< Entries in each of the two TLUT uploads. */
    ENERGY_GAUGE_FIRST_PALETTE = 1,         /*!< First of two consecutive gauge TLUT palettes. */
    ENERGY_GAUGE_OPAQUE_COMPONENT = 255     /*!< White primitive colour and opacity component. */
};

/** Energy percentage multiplier before signed truncation to a palette-entry count.
 * @ghidraAddress USA: 0x8009c948
 */
#define ENERGY_GAUGE_ENERGY_SCALE 0.32
/** Opaque inactive grey encoded as RGBA5551. */
#define ENERGY_GAUGE_INACTIVE_COLOR GPACK_RGBA5551(40, 40, 40, 1)

/** Two 32-entry frame banks for one viewport, with a 128-byte viewport stride. */
typedef u16 EnergyGaugePaletteBanks[SCENE_MATRIX_BANK_COUNT][ENERGY_GAUGE_PALETTE_COLORS];

/** Complete four-viewport weapon-energy palette allocation of 512 bytes.
 * The next independent global starts at 0x801806d8. Frame-bank indices are zero or one.
 * @ghidraAddress USA: 0x801804d8
 */
extern EnergyGaugePaletteBanks g_awWeaponEnergyGaugePaletteBuffers[ENERGY_GAUGE_VIEWPORTS];

/** Draw weapon energy by replacing two sections of the HUD texture palette.
 * Load the texture's original 256-entry palette, fill the selected 32-entry working bank
 * with inactive grey, then copy the active gradient prefix. Energy times 0.32 is evaluated
 * in double precision and truncated toward zero. Counts above 32 clamp to 32; nonpositive
 * counts copy no gradient entries. Reload the two 16-entry palette sections and draw the
 * CI8 rectangle. The racer is unchanged, including for finished racers.
 * @param racer Readable racer with a finite weaponEnergy value.
 * @param x Gauge origin X in screen pixels, forwarded unchanged to the rectangle renderer.
 * @param y Gauge origin Y in screen pixels, forwarded unchanged to the rectangle renderer.
 * @pre HUD atlas descriptor five and its palette are loaded. Viewport is zero through three
 * and frame bank is zero or one. Graphics storage has room for twenty direct commands plus
 * rectangle submission. The scaled energy converts to signed 32 bits. Palette storage,
 * atlas descriptors, input racer, and graphics commands do not overlap.
 * @ghidraAddress USA: 0x800bc40c
 */
void DrawRacerWeaponEnergyGauge(RacerPhysicsStateCandidate *racer, s32 x, s32 y);

#endif
