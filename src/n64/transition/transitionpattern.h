#ifndef XG1_TRANSITIONPATTERN_H
#define XG1_TRANSITIONPATTERN_H
#include "n64/graphics/framebuffer.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/transition/framebuffertransition.h"

enum {
    TRANSITION_WIDTH = 320,
    TRANSITION_HEIGHT = 240,
    TRANSITION_FIXED_ONE = 65536,
    TRANSITION_OPAQUE_ALPHA = 255,
    TRANSITION_FAR_DEPTH = 65535,
    TRANSITION_STRIP_COUNT = 8,
    TRANSITION_STRIP_WIDTH = 40,
    TRANSITION_TILE_COLUMNS = 10,
    TRANSITION_TILE_ROWS = 8,
    TRANSITION_TILE_WIDTH = 32,
    TRANSITION_TILE_HEIGHT = 30,
    TRANSITION_TILE_COUNT = 80,
    TRANSITION_LEFT_TO_RIGHT = 0,
    TRANSITION_RIGHT_TO_LEFT = 1,
    TRANSITION_TOP_TO_BOTTOM = 2,
    TRANSITION_BOTTOM_TO_TOP = 3,
    TRANSITION_VERTICAL_STRIPS = 4,
    TRANSITION_DISSOLVE = 5,
    TRANSITION_DIAGONAL_CORNERS = 6,
    TRANSITION_DIAGONAL_FIRST_CORNER = 7,
    TRANSITION_DIAGONAL_SECOND_CORNER = 8
};
#define TRANSITION_DEPTH_RENDER_MODE                                                               \
    (Z_UPD | IM_RD | CVG_DST_SAVE | FORCE_BL |                                                     \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_MEM, G_BL_1MA) |                                         \
     GBL_c2(G_BL_CLR_IN, G_BL_0, G_BL_CLR_MEM, G_BL_1MA))
#define TRANSITION_COLOR_RENDER_MODE                                                               \
    (Z_UPD | CVG_DST_FULL | ALPHA_CVG_SEL |                                                        \
     GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM) |                                    \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM))
#define TRANSITION_MIN(a, b) ((a) < (b) ? (a) : (b))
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
