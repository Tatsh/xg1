#ifndef XG1_N64_FADINGRACESTATUS_H
#define XG1_N64_FADINGRACESTATUS_H

/**
 * @file
 * Layout, colours, and drawing helpers of the fading pause panel and its quit and restart
 * confirmations.
 */

#include "n64/frontend/pausemenu.h"
#include "n64/results/resultsinit.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/runtime/raceworker.h"
#include "n64/text/font.h"

/**
 * Opacities, text layout, and panel edges of the pause panel. Positions are in screen pixels;
 * row offsets are relative to the vertical reference of the panel.
 */
enum {
    PAUSE_PANEL_MAX_ALPHA = 255,            /*!< Full opacity and the largest selection value. */
    PAUSE_PANEL_BACKGROUND_GRAY = 64,       /*!< Grey level of the panel background. */
    PAUSE_PANEL_WHITE = 255,                /*!< Colour level of the white divider and edges. */
    PAUSE_PANEL_FONT_SCALE = 16,            /*!< Font height of the panel text. */
    PAUSE_PANEL_TEXT_REGION_WIDTH = 2,      /*!< Styled-text region width argument. */
    PAUSE_PANEL_TEXT_REGION_HEIGHT = 2,     /*!< Styled-text region height argument. */
    PAUSE_PANEL_EXPANDED_OFFSET = 10,       /*!< Upward shift of the text with a restart row. */
    PAUSE_PANEL_TEXT_X_OFFSET = 1,          /*!< Leftward shift of the centred text. */
    PAUSE_PANEL_TITLE_OFFSET = -28,         /*!< Vertical offset of the heading. */
    PAUSE_PANEL_FIRST_ROW_OFFSET = 6,       /*!< Vertical offset of the first menu row. */
    PAUSE_PANEL_SECOND_ROW_OFFSET = 30,     /*!< Vertical offset of the second menu row. */
    PAUSE_PANEL_THIRD_ROW_OFFSET = 54,      /*!< Vertical offset of the third menu row. */
    PAUSE_PANEL_CONFIRM_FIRST_OFFSET = 16,  /*!< Yes row offset of the expanded confirmation. */
    PAUSE_PANEL_CONFIRM_SECOND_OFFSET = 40, /*!< No row offset of the expanded confirmation. */
    PAUSE_PANEL_TEXT_BASE = 169,            /*!< First two colour bytes of an unselected row. */
    PAUSE_PANEL_TEXT_RED_BASE = 170,        /*!< Third colour byte of an unselected row. */
    PAUSE_PANEL_TEXT_SHADOW = 0xc0c0c0,     /*!< Colour of the heading. */
    PAUSE_PANEL_LEFT = 80,                  /*!< Left edge of the panel. */
    PAUSE_PANEL_RIGHT = 240,                /*!< Right edge of the panel. */
    PAUSE_PANEL_TOP = 76,                   /*!< Top edge of the panel. */
    PAUSE_PANEL_BOTTOM = 164,               /*!< Bottom edge of the panel. */
    PAUSE_PANEL_EXPANDED_TOP = 66,          /*!< Top edge of the panel with a restart row. */
    PAUSE_PANEL_EXPANDED_BOTTOM = 174,      /*!< Bottom edge of the panel with a restart row. */
    PAUSE_PANEL_DIVIDER = 100,              /*!< Row of the divider below the heading. */
    PAUSE_PANEL_EXPANDED_DIVIDER = 90       /*!< Divider row of the panel with a restart row. */
};
/**
 * Select the smaller value, preferring the first argument when equal.
 *
 * @param a First value, evaluated up to twice.
 * @param b Second value, evaluated up to twice.
 * @return The smaller argument.
 */
#define PAUSE_PANEL_MIN(a, b) ((a) <= (b) ? (a) : (b))
/**
 * Select the larger value, preferring the first argument when equal.
 *
 * @param a First value, evaluated up to twice.
 * @param b Second value, evaluated up to twice.
 * @return The larger argument.
 */
#define PAUSE_PANEL_MAX(a, b) ((a) >= (b) ? (a) : (b))
/**
 * Clamp a value to zero through 255.
 *
 * @param a Value, evaluated more than once.
 * @return The clamped value.
 */
#define PAUSE_PANEL_CLAMP(a) PAUSE_PANEL_MAX(0, PAUSE_PANEL_MIN(a, PAUSE_PANEL_MAX_ALPHA))
/**
 * Absolute value.
 *
 * @param a Value, evaluated more than once.
 * @return The magnitude of the value.
 */
#define PAUSE_PANEL_ABS(a) ((a) < 0 ? -(a) : (a))
/**
 * Triangle weight that peaks at 255 when the selection is 255 and falls by one per unit away
 * from it.
 *
 * @param a Smoothed selection, evaluated more than once.
 * @return The weight of the middle row.
 */
#define PAUSE_PANEL_TRIANGLE(a)                                                                    \
    (PAUSE_PANEL_MAX_ALPHA - PAUSE_PANEL_ABS((a) - PAUSE_PANEL_MAX_ALPHA))
/**
 * Opaque row colour for a selection weight. A weight of zero gives the unselected colour, and
 * the highlight grows with the weight.
 *
 * @param a Selection weight zero through 255, evaluated more than once.
 * @return The packed row colour.
 */
#define PAUSE_PANEL_COLOR(a)                                                                       \
    (((a) / 3 + PAUSE_PANEL_TEXT_BASE) | (((a) / 3 + PAUSE_PANEL_TEXT_BASE) << 8) |                \
     ((PAUSE_PANEL_TEXT_RED_BASE - (a) * 2 / 3) << 16) | 0xff000000U)
/**
 * Emit a texture rectangle that fills a pixel rectangle with the primitive colour.
 *
 * @param left Left edge in pixels.
 * @param top Top edge in pixels.
 * @param right Right edge in pixels.
 * @param bottom Bottom edge in pixels.
 */
#define PAUSE_PANEL_RECT(left, top, right, bottom)                                                 \
    gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,                                           \
                        (left) << G_TEXTURE_IMAGE_FRAC,                                            \
                        (top) << G_TEXTURE_IMAGE_FRAC,                                             \
                        (right) << G_TEXTURE_IMAGE_FRAC,                                           \
                        (bottom) << G_TEXTURE_IMAGE_FRAC,                                          \
                        G_TX_RENDERTILE,                                                           \
                        0,                                                                         \
                        0,                                                                         \
                        0,                                                                         \
                        0)
#endif
