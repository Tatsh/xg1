#ifndef XG1_N64_LOCALIZEDBANNER_H
#define XG1_N64_LOCALIZEDBANNER_H

/**
 * @file
 * Colour and text state of the animated localised text banner, and the banner renderer.
 */

#include "common/libultra/include/ultratypes.h"

/** Localised menu text identifier selected when the banner starts.
 * @ghidraAddress USA: 0x8015c8a0
 */
extern s32 g_nLocalizedTextBannerTextId;
/** Initial red channel, from zero through 255.
 * @ghidraAddress USA: 0x8015c8a8
 */
extern u8 g_bLocalizedTextBannerFromRed;
/** Initial green channel, from zero through 255.
 * @ghidraAddress USA: 0x8015c8a9
 */
extern u8 g_bLocalizedTextBannerFromGreen;
/** Initial blue channel, from zero through 255.
 * @ghidraAddress USA: 0x8015c8aa
 */
extern u8 g_bLocalizedTextBannerFromBlue;
/** Final red channel, from zero through 255.
 * @ghidraAddress USA: 0x8015c8ab
 */
extern u8 g_bLocalizedTextBannerToRed;
/** Final green channel, from zero through 255.
 * @ghidraAddress USA: 0x8015c8ac
 */
extern u8 g_bLocalizedTextBannerToGreen;
/** Final blue channel, from zero through 255.
 * @ghidraAddress USA: 0x8015c8ad
 */
extern u8 g_bLocalizedTextBannerToBlue;
/** Eight-byte, zero-terminated font format shared by all banner text.
 * @ghidraAddress USA: 0x8004c024
 */
extern char g_szLocalizedTextBannerFormat[8];
/** Opacity ramp multiplier, 512 units per phase unit in single precision.
 * @ghidraAddress USA: 0x8004c02c
 */
extern const f32 g_flLocalizedTextBannerOpacitySlope;
/** Opacity ramp offset, 256 units in single precision.
 * @ghidraAddress USA: 0x8004c030
 */
extern const f32 g_flLocalizedTextBannerOpacityOffset;
/** Peak opacity before truncation, 255 in single precision.
 * @ghidraAddress USA: 0x8004c034
 */
extern const f32 g_flLocalizedTextBannerPeakOpacity;
/** Unit value for the initial colour weight, evaluated in double precision.
 * @ghidraAddress USA: 0x8004c038
 */
extern const f64 g_dLocalizedTextBannerPhaseComplement;
/** Phase origin for depth translation, 0.4 in double precision.
 * @ghidraAddress USA: 0x8004c040
 */
extern const f64 g_dLocalizedTextBannerDepthOrigin;
/** Depth translation multiplier, 1024 units per phase unit in double precision.
 * @ghidraAddress USA: 0x8004c048
 */
extern const f64 g_dLocalizedTextBannerDepthScale;
/** Unit scale for the banner modelview transform.
 * @ghidraAddress USA: 0x8004c050
 */
extern const f32 g_flLocalizedTextBannerScale;
/** Horizontal banner translation, 160 scene units.
 * @ghidraAddress USA: 0x8004c054
 */
extern const f32 g_flLocalizedTextBannerCenterX;
/** Vertical banner translation, 120 scene units.
 * @ghidraAddress USA: 0x8004c058
 */
extern const f32 g_flLocalizedTextBannerCenterY;

/** Draw the current localised banner with interpolated colour, opacity, and depth.
 * Capture the phase and allocate one modelview matrix from the current menu frame before
 * invoking graphics services. Opacity is the nonnegative part of 255 minus the absolute
 * value of phase times 512 minus 256. Each colour channel combines a double-precision
 * initial contribution with a single-precision final contribution, then truncates to an
 * integer. Depth is (phase minus 0.4) times 1024, rounded once to single precision.
 * Load the modelview and menu perspective matrices, begin font rendering, select quad mode
 * at zero vertex depth, and resolve the current text identifier. Render centred text at local (0,
 * -4) in a one-unit-wide, 240-unit-high region with a 16-unit font. The packed text colour has red
 * in its low byte and opacity in its high byte. End font rendering after the text pass.
 * @pre Phase is finite and normally in zero through one. Colour and opacity conversions
 * fit signed 32 bits. The current menu frame has a free matrix slot. Matrix, font, text,
 * and graphics services are initialised, with sufficient command storage.
 * @ghidraAddress USA: 0x80060be4
 */
void DrawAnimatedLocalizedTextBanner(void);

#endif
