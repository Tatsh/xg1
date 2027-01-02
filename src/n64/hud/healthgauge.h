#ifndef XG1_N64_HEALTHGAUGE_H
#define XG1_N64_HEALTHGAUGE_H

/**
 * @file
 * The health gauge of the graphical race HUDs, its impact overlay, and its per-viewport palette
 * banks.
 */

#include "n64/hud/hud.h"
#include "n64/hud/racehud.h"
#include "n64/hud/raceprogressstrip.h"
#include "n64/hud/speedometer.h"

/** Health gauge atlas indices, palette dimensions, and overlay position. */
enum {
    HEALTH_GAUGE_VIEWPORTS = 4, /*!< Complete viewport slots before the weapon-energy palettes. */
    HEALTH_GAUGE_TEXTURE = 0,   /*!< Health gauge texture in the HUD atlas. */
    HEALTH_GAUGE_FLASH_TEXTURE = 38,        /*!< Impact-flash overlay texture in the HUD atlas. */
    HEALTH_GAUGE_PALETTE_COLORS = 32,       /*!< Writable RGBA5551 entries per frame bank. */
    HEALTH_GAUGE_PALETTE_SLICE_COLORS = 16, /*!< Entries uploaded by each TLUT command group. */
    HEALTH_GAUGE_FIRST_PALETTE = 1,         /*!< First of two consecutive gauge TLUT palettes. */
    HEALTH_GAUGE_FLASH_Y = 4                /*!< Flash overlay offset from Y, in pixels. */
};

/** Multiplier of health before truncation to a signed active-colour count. */
#define HEALTH_GAUGE_HEALTH_SCALE 0.32
/** Multiplier of the signed impact timer before conversion to unsigned primitive alpha. */
#define HEALTH_GAUGE_FLASH_ALPHA_SCALE 4.25
/** Opaque grey for inactive entries, encoded as RGBA5551. */
#define HEALTH_GAUGE_INACTIVE_COLOR GPACK_RGBA5551(40, 40, 40, 1)

/** Two frame banks per viewport, each with 32 RGBA5551 health colours. */
typedef u16 HealthGaugePaletteBanks[SCENE_MATRIX_BANK_COUNT][HEALTH_GAUGE_PALETTE_COLORS];

/**
 * Complete 512-byte health palette allocation indexed by viewport, frame bank, and colour.
 * Four viewport slots stride 128 bytes and end at the weapon-energy palette base, 0x801804d8.
 * @ghidraAddress USA: 0x801802d8
 */
extern HealthGaugePaletteBanks g_awHealthGaugePaletteBuffers[HEALTH_GAUGE_VIEWPORTS];

/**
 * Draw the health gauge and optional white impact overlay for one racer.
 * During racing, health times 0.32 truncates to a signed count and refreshes the cache.
 * Finished racers use the existing cache. Displayed occupancy clamps only above 32;
 * negative counts activate zero colours. The cache retains its unclamped value.
 * The current viewport and frame bank select writable palette storage. A nonzero
 * impact timer draws the overlay with the low byte of unsigned(timer times 4.25) as alpha.
 * Drawing updates shared palettes and graphics state; concurrent calls are unsupported.
 * @param racer Nonnull racer state; cachedHudHealth may change before drawing callbacks.
 * @param x Gauge and flash origin X, in screen pixels.
 * @param y Gauge origin Y, in screen pixels; flash is four pixels below the origin.
 * @pre Current viewport and frame-bank indices select allocated palette storage.
 * The HUD atlas has textures zero and 38 with valid image data. Graphics buffers have
 * sufficient space. Health is finite and its scaled value fits a signed integer.
 * The nonnegative impact timer times 4.25 fits an unsigned integer; Y plus four fits signed.
 * @ghidraAddress USA: 0x800bc00c
 */
void DrawRacerHealthGauge(RacerPhysicsStateCandidate *racer, s32 x, s32 y);

#endif
