#ifndef XG1_N64_SPEEDOMETER_H
#define XG1_N64_SPEEDOMETER_H

#include "graphicsmemory.h"
#include "racerphysics.h"
#include "texturequad.h"

/** Palette lengths, atlas indices, and digit positions used by the original speedometer. */
enum {
    SPEEDOMETER_PALETTE_COLORS = 64,       /*!< Number of colours generated for the gauge. */
    SPEEDOMETER_PALETTE_SLICE_COLORS = 16, /*!< Entries uploaded into each TLUT palette bank. */
    SPEEDOMETER_FIRST_GAUGE_PALETTE = 1,   /*!< First of four consecutive gauge palette banks. */
    SPEEDOMETER_GAUGE_TEXTURE = 1,         /*!< Gauge texture index in the current HUD atlas. */
    SPEEDOMETER_DIGIT_TEXTURE_BASE = 6,    /*!< Atlas index of the decimal zero texture. */
    SPEEDOMETER_ONES_X = 30, /*!< Ones digit offset from the supplied X coordinate, in pixels. */
    SPEEDOMETER_TENS_X = 23, /*!< Tens digit offset from the supplied X coordinate, in pixels. */
    SPEEDOMETER_HUNDREDS_X = 16,    /*!< Hundreds digit offset from X, in pixels. */
    SPEEDOMETER_NO_BOOST_TIMER = -1 /*!< Inactive boost-timer slot value. */
};

/** Opaque grey used for inactive gauge entries, encoded as RGBA5551. */
#define SPEEDOMETER_INACTIVE_COLOR GPACK_RGBA5551(40, 40, 40, 1)

/** Two frame banks per viewport, each with 64 RGBA5551 gauge colours. */
typedef u16 SpeedometerPaletteBanks[SCENE_MATRIX_BANK_COUNT][SPEEDOMETER_PALETTE_COLORS];

/**
 * Previously rendered palette bank for each viewport; the original array bound is unrecovered.
 * Paused draws write zero instead of the active frame bank.
 * @ghidraAddress USA: 0x8017f140
 */
extern s32 g_anSpeedometerPreviousPaletteBanks[];

/**
 * Writable palette banks indexed by viewport, frame bank, and colour entry.
 * Viewport stride is 256 bytes; the original viewport-array bound is unrecovered.
 * @ghidraAddress USA: 0x8017f158
 */
extern SpeedometerPaletteBanks g_aawSpeedometerPaletteBuffers[];

/**
 * Gradient table whose first 64 RGBA5551 entries supply active gauge colours.
 * The original allocation extent is unrecovered.
 * @ghidraAddress USA: 0x80109000
 */
extern const u16 g_awSpeedometerGradient[];

/**
 * Palette whose first 16 RGBA5551 entries replace HUD palette zero during selected boost frames.
 * The original allocation extent is unrecovered.
 * @ghidraAddress USA: 0x801090e0
 */
extern const u16 g_awSpeedometerBoostPalette[];

/**
 * Multiplier converting frame-displacement magnitude to displayed speed; the ROM value is 3.
 * @ghidraAddress USA: 0x8009c920
 */
extern const f32 g_flSpeedometerDisplayScale;

/**
 * Multiplier converting forward speed to active gauge colours; the ROM value is two thirds.
 * @ghidraAddress USA: 0x8009c928
 */
extern const f64 g_dSpeedometerGaugeScale;

/**
 * Draw a CI8 texture as a screen rectangle using previously loaded palettes.
 * @param[in] texture Nonnull texture descriptor with readable bitmap data.
 * @param[in] x Horizontal screen coordinate in pixels.
 * @param[in] y Vertical screen coordinate in pixels.
 * @ghidraAddress USA: 0x800ba204
 */
void DrawCi8TextureScreenRectangle(Ci8Texture *texture, s32 x, s32 y);

/**
 * Draw the speed gauge and up to three decimal speed digits for one racer.
 *
 * A finished racer uses cached speed; otherwise displacement magnitude times three refreshes
 * the cache. Gauge occupancy truncates forward speed times two thirds and clamps only above
 * 64. Boost timers and the previously rendered palette bank control palette-zero replacement.
 * Digits suppress leading zeroes and retain the low three digits for values above 999.
 * The current viewport and frame bank select writable palette storage. Paused draws reset
 * viewport bank history to zero. Drawing updates shared state; concurrent calls are unsupported.
 * @param[in,out] racer Racer state with valid boost count and timer slots; may update cached speed.
 * @param[in] x Gauge origin X in pixels; digit offsets are added without clipping.
 * @param[in] y Gauge and digit origin Y in pixels.
 * @pre Current viewport and frame-bank indices select allocated palette storage. The graphics
 * cursor has sufficient command space. Cached speed is nonnegative. Speeds are finite and scaled
 * conversions fit signed integers. Boost count does not exceed the six available timer slots.
 * @ghidraAddress USA: 0x800bb93c
 */
void DrawRacerSpeedometer(RacerPhysicsStateCandidate *racer, s32 x, s32 y);

#endif
