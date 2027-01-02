#ifndef XG1_N64_RESULTSCELL_H
#define XG1_N64_RESULTSCELL_H

/**
 * @file
 * Reveal timing, gradient, text, and sprite constants of the animated results cells.
 */

#include "n64/results/postraceresults.h"

/** Cell reveal timing, rotation units, text layout, and sprite rendering parameters. */
enum {
    RESULTS_CELL_HIDDEN = -1,     /*!< Negative opacity for a cell whose reveal has not started. */
    RESULTS_CELL_OPAQUE = 255,    /*!< Full eight-bit opacity and reveal endpoint. */
    RESULTS_CELL_HALF_TURN = 180, /*!< Angle at the middle of a complete flip, in degrees. */
    RESULTS_CELL_FULL_TURN = 360, /*!< Complete flip angle in degrees. */
    RESULTS_CELL_GRADIENT_OFFSET = 64,     /*!< Horizontal gradient displacement in pixels. */
    RESULTS_CELL_REVEAL_COLUMN_STEP = 2,   /*!< Delay numerator step per reveal column. */
    RESULTS_CELL_REVEAL_TICKS = 60,        /*!< Tick multiplier before the reveal-delay division. */
    RESULTS_CELL_REVEAL_DIVISOR = 8,       /*!< Denominator of the column reveal delay. */
    RESULTS_CELL_REVEAL_OPACITY_STEP = 16, /*!< Opacity increase per positive reveal tick. */
    RESULTS_CELL_TEXT_BASELINE = 2,        /*!< Pixel baseline offset after the height fraction. */
    RESULTS_CELL_BASELINE_NUMERATOR = 5,   /*!< Numerator of the row-height baseline fraction. */
    RESULTS_CELL_BASELINE_DIVISOR = 8,     /*!< Denominator of the row-height baseline fraction. */
    RESULTS_CELL_FONT_HEIGHT = 16,         /*!< Styled-text font height in pixels. */
    RESULTS_CELL_TEXT_REGION_HEIGHT = 1,   /*!< Styled-text region height argument. */
    RESULTS_CELL_SUBPIXELS = 4,            /*!< Quarter pixels per whole pixel. */
    RESULTS_CELL_SPRITE_SCALE = 0xc000     /*!< Base unsigned 16.16 sprite scale. */
};

/** Unit sprite and text scale before reveal zoom. */
#define RESULTS_CELL_SCALE_ONE 1.0f
/** Double-precision zoom increase per missing opacity unit. */
#define RESULTS_CELL_ZOOM_OPACITY_SCALE (1.0 / 256.0)
/** Double-precision base added before squaring reveal zoom. */
#define RESULTS_CELL_ZOOM_BASE 1.0
/** Right-edge top brightness used by panel-gradient interpolation. */
#define RESULTS_CELL_GRADIENT_TOP_RIGHT 80.0f
/** Left-edge top brightness used by panel-gradient interpolation. */
#define RESULTS_CELL_GRADIENT_TOP_LEFT 160.0
/** Right-edge bottom brightness used by panel-gradient interpolation. */
#define RESULTS_CELL_GRADIENT_BOTTOM_RIGHT 32.0f
/** Left-edge bottom brightness used by panel-gradient interpolation. */
#define RESULTS_CELL_GRADIENT_BOTTOM_LEFT 64.0
/** Unit-scale tolerance before selecting scaled glyph rendering. */
#define RESULTS_CELL_SCALE_EPSILON 0.001
/** Full white RGB without an alpha byte. */
#define RESULTS_CELL_WHITE_RGB 0x00ffffffU
/** Repeat a supplied brightness value in the three RGB byte positions.
 * @param value Brightness zero through 255, evaluated three times without side effects.
 * @return Packed RGB colour with zero alpha for a valid brightness argument.
 */
#define RESULTS_CELL_GRAY_RGB(value) ((u32)(value) | ((u32)(value) << 8) | ((u32)(value) << 16))

#endif
