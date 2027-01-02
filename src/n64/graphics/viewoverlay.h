#ifndef XG1_VIEWOVERLAY_H
#define XG1_VIEWOVERLAY_H

/**
 * @file
 * The colour overlay drawn over a race viewport and the black dividers between split-screen
 * viewports.
 */

#include "ultratypes.h"

/**
 * Red component of the primitive colour of the viewport overlay.
 *
 * @ghidraAddress USA: 0x8015d7f4
 */
extern u8 g_bViewportAccumulatedFlashRed;

/**
 * Green component of the primitive colour of the viewport overlay.
 *
 * @ghidraAddress USA: 0x8015d7f5
 */
extern u8 g_bViewportAccumulatedFlashGreen;

/**
 * Blue component of the primitive colour of the viewport overlay.
 *
 * @ghidraAddress USA: 0x8015d7f6
 */
extern u8 g_bViewportAccumulatedFlashBlue;

/**
 * Alpha of the viewport overlay. The race viewport renderer resets it to zero before it draws a
 * view and draws the overlay rectangle over the viewport after the scene when it is positive.
 *
 * @ghidraAddress USA: 0x8015d7f0
 */
extern s32 g_nViewportAccumulatedFlashOpacity;

/**
 * Set the colour and alpha of the overlay drawn over the current race viewport.
 *
 * @param red The red component, truncated to 8 bits.
 * @param green The green component, truncated to 8 bits.
 * @param blue The blue component, truncated to 8 bits.
 * @param opacity The alpha; a value of zero or below disables the overlay.
 * @ghidraAddress USA: 0x8006b184
 */
void SetCameraViewOverlayColor(s32 red, s32 green, s32 blue, s32 opacity);

/**
 * Fill the black horizontal divider from (0, 119) to (320, 120) between an upper and a lower
 * viewport.
 *
 * @ghidraAddress USA: 0x8006a6a0
 */
void DrawHorizontalViewportDivider(void);

/**
 * Fill the black vertical divider from (159, 0) to (160, 240) between a left and a right viewport.
 *
 * @ghidraAddress USA: 0x8006a748
 */
void DrawVerticalViewportDivider(void);

/**
 * Fill the full-width horizontal and full-height vertical black dividers between four viewports.
 *
 * @ghidraAddress USA: 0x8006a7f4
 */
void DrawFourViewportDividers(void);

/**
 * Fill the left half of the horizontal divider, the upper half of the vertical divider, and the
 * whole lower-right quarter from (159, 119) to (320, 240) in black.
 *
 * @ghidraAddress USA: 0x8006a8bc
 */
void MaskUnusedLowerRightViewport(void);

/**
 * Fill the full-width horizontal divider and the vertical divider of the lower half from
 * (159, 120) to (160, 240) in black.
 *
 * @ghidraAddress USA: 0x8006aa68
 */
void DrawHorizontalSplitAndLowerDivider(void);

/**
 * Fill the full-height vertical divider and the horizontal divider of the right half from
 * (160, 119) to (320, 120) in black.
 *
 * @ghidraAddress USA: 0x8006a99c
 */
void DrawVerticalSplitAndRightDivider(void);

#endif
