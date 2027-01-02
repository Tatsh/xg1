#ifndef XG1_TRANSITIONPATTERN_H
#define XG1_TRANSITIONPATTERN_H

/**
 * @file
 * Screen geometry, pattern selectors, render modes, and the top and bottom screen wipe of the
 * screen transition patterns.
 */

#include "n64/graphics/framebuffer.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/transition/framebuffertransition.h"

/** Screen geometry, fixed-point units, and pattern selectors of the screen transition. */
enum {
    TRANSITION_WIDTH = 320,          /*!< Screen width in pixels. */
    TRANSITION_HEIGHT = 240,         /*!< Screen height in pixels. */
    TRANSITION_FIXED_ONE = 65536,    /*!< One whole unit of 16.16 progress. */
    TRANSITION_OPAQUE_ALPHA = 255,   /*!< Primitive alpha of the coloured region. */
    TRANSITION_FAR_DEPTH = 65535,    /*!< Primitive depth of the coloured region. */
    TRANSITION_STRIP_COUNT = 8,      /*!< Strips of the vertical-strip pattern. */
    TRANSITION_STRIP_WIDTH = 40,     /*!< Width of each strip in pixels. */
    TRANSITION_TILE_COLUMNS = 10,    /*!< Tile columns of the dissolve pattern. */
    TRANSITION_TILE_ROWS = 8,        /*!< Tile rows of the dissolve pattern. */
    TRANSITION_TILE_WIDTH = 32,      /*!< Width of each dissolve tile in pixels. */
    TRANSITION_TILE_HEIGHT = 30,     /*!< Height of each dissolve tile in pixels. */
    TRANSITION_TILE_COUNT = 80,      /*!< Tiles of the dissolve pattern. */
    TRANSITION_LEFT_TO_RIGHT = 0,    /*!< Boundary at progress times the width from the left. */
    TRANSITION_RIGHT_TO_LEFT = 1,    /*!< Boundary at progress times the width from the right. */
    TRANSITION_TOP_TO_BOTTOM = 2,    /*!< Boundary at progress times the height from the top. */
    TRANSITION_BOTTOM_TO_TOP = 3,    /*!< Boundary at progress times the height from the bottom. */
    TRANSITION_VERTICAL_STRIPS = 4,  /*!< Centred strips that widen with progress. */
    TRANSITION_DISSOLVE = 5,         /*!< Tiles whose order in the tile table is below progress. */
    TRANSITION_DIAGONAL_CORNERS = 6, /*!< Both coloured corners at one minus progress. */
    TRANSITION_DIAGONAL_FIRST_CORNER = 7, /*!< Coloured upper-left corner at twice one minus
                                               progress, lower-right complement at twice
                                               progress, each clamped to one. */
    TRANSITION_DIAGONAL_SECOND_CORNER = 8 /*!< Upper-left complement at twice progress,
                                               coloured lower-right corner at twice one minus
                                               progress, each clamped to one. */
};
/**
 * Blender mode that writes primitive depth and retains the framebuffer colour.
 */
#define TRANSITION_DEPTH_RENDER_MODE                                                               \
    (Z_UPD | IM_RD | CVG_DST_SAVE | FORCE_BL |                                                     \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_MEM, G_BL_1MA) |                                         \
     GBL_c2(G_BL_CLR_IN, G_BL_0, G_BL_CLR_MEM, G_BL_1MA))
/**
 * Blender mode that writes primitive depth and the primitive colour with full coverage.
 */
#define TRANSITION_COLOR_RENDER_MODE                                                               \
    (Z_UPD | CVG_DST_FULL | ALPHA_CVG_SEL |                                                        \
     GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM) |                                    \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM))
/**
 * Select the lesser value; arguments may be evaluated more than once.
 *
 * @param a The first value, selected when it is strictly less.
 * @param b The second value.
 */
#define TRANSITION_MIN(a, b) ((a) < (b) ? (a) : (b))
/**
 * Select the greater value; arguments may be evaluated more than once.
 *
 * @param a The first value.
 * @param b The second value, selected when the values are equal.
 */
#define TRANSITION_MAX(a, b) ((a) <= (b) ? (b) : (a))

/** Draw matching top and bottom fill rectangles over the active framebuffer.
 * Clamp the extent to half the screen and the red fill component to zero;
 * negative extents and overflow of the RGBA5551 conversion follow the ROM.
 * @param amount Fraction of screen closure supplied by the scheduler.
 * @pre The full-viewport setup list and display-list cursor are valid.
 * @ghidraAddress USA: 0x80051aa4
 */
void RenderTopBottomScreenWipe(f32 amount);
#endif
