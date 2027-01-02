#ifndef XG1_N64_MENUPANEL_H
#define XG1_N64_MENUPANEL_H

/**
 * @file
 * Animation of a menu panel towards its position, scale, opacity, and selection targets.
 */

#include "n64/frontend/menuentry.h"

/** Original panel interpolation, position snapping, and highlight parameters. */
enum {
    MENU_PANEL_ANIMATING = 8,       /*!< Flag set while position lies beyond the snap distance. */
    MENU_PANEL_SMOOTH_WEIGHT = 11,  /*!< Previous-value weight in each interpolation pass. */
    MENU_PANEL_SMOOTH_DIVISOR = 12, /*!< Divisor after adding the target value. */
    MENU_PANEL_VALUE_SNAP_DISTANCE = 2, /*!< Strict distance threshold for scalar snapping. */
    MENU_PANEL_POSITION_SNAP_DISTANCE =
        32768,                      /*!< Inclusive half-pixel threshold in 16.16 units. */
    MENU_PANEL_HIGHLIGHT_MAX = 255, /*!< Highlight opacity used for a selected panel. */
    MENU_PANEL_HIGHLIGHT_STEP = 24  /*!< Highlight change per animated update. */
};

/**
 * Animate a panel towards its position, scale, opacity, and selection targets.
 * When both coordinate differences are within half a pixel, apply position immediately,
 * clear the animating flag, and smooth scale four times. Otherwise smooth each coordinate
 * and scale once and set the animating flag, even if interpolation arrives at the target.
 * Each interpolation computes (previous * 11 + target) / 12 and snaps when the previous
 * value differs by less than two units or interpolation would produce no change.
 * Coordinate and opacity division truncates towards zero. Scale arithmetic wraps unsigned
 * 32 bits, and its distance test uses unsigned subtraction rather than absolute distance.
 * Opacity smooths once; highlight rises or falls by twenty-four, with endpoint saturation.
 * A nonzero snap bypasses interpolation and applies all targets and highlight endpoints.
 * @param panel Writable panel with initialised animated coordinates and style fields.
 * @param x Target horizontal coordinate in signed 16.16 pixels.
 * @param y Target vertical coordinate in signed 16.16 pixels.
 * @param scale Target scale in unsigned 16.16 units.
 * @param opacity Target opacity from zero through 255.
 * @param selected Nonzero selects the highlighted appearance.
 * @param snap Nonzero applies the targets immediately; zero advances animation.
 * @pre panel is nonnull. Signed coordinate differences, absolute values, and weighted
 * coordinate/opacity sums fit signed 32 bits. Normal opacity and highlight values are 0..255.
 * Existing highlight above 255 remains unchanged when selected and decreases when unselected.
 * Unrelated entry fields and flag bits are preserved. No graphics resources are required.
 * @ghidraAddress USA: 0x800e0734
 */
void AnimateMenuPanelTransformAndFade(
    MenuEntry *panel, s32 x, s32 y, u32 scale, s32 opacity, s32 selected, s32 snap);

#endif
