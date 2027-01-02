#ifndef XG1_N64_TOPLEFTWIPE_H
#define XG1_N64_TOPLEFTWIPE_H

/**
 * @file
 * Screen wipe of complementary depth and colour regions meeting at the upper-left corner.
 */

#include "common/libultra/include/ultratypes.h"

/** Vertex roles in the two complementary upper-left diagonal regions. */
enum {
    TOP_LEFT_WIPE_CORNER = 0,      /*!< Fixed upper-left screen corner. */
    TOP_LEFT_WIPE_TOP_EDGE = 1,    /*!< Moving point along the top edge. */
    TOP_LEFT_WIPE_LEFT_EDGE = 2,   /*!< Moving point along the left edge. */
    TOP_LEFT_WIPE_TOP_RIGHT = 3,   /*!< Fixed upper-right screen corner. */
    TOP_LEFT_WIPE_BOTTOM_LEFT = 4, /*!< Fixed lower-left screen corner. */
    TOP_LEFT_WIPE_VERTEX_COUNT = 5 /*!< Complete vertices reserved for this wipe. */
};

/** Draw complementary depth and colour regions meeting at the upper-left corner.
 * Reserve five menu vertices and initialise every field, including zero vertex alpha.
 * Moving edge coordinates use signed progress times screen width or height, divided by
 * 65536 towards zero. Emit eleven graphics commands. The first region uses depth-only
 * state at depth zero. Its complement uses the incoming opaque primitive colour and
 * maximum depth, with render mode selected by the shared depth-only flag.
 * @param progress Signed 16.16 progress, normally zero through 65536; not clamped.
 * @param red Primitive red component; only its low byte enters the command.
 * @param green Primitive green component; only its low byte enters the command.
 * @param blue Primitive blue component; only its low byte enters the command.
 * @param colorCorner Nonzero colours the corner triangle; zero colours its complement.
 * @pre The current menu frame has five free vertices and the display list has eleven
 * free command slots. Screen-space transform and primitive-colour combination are active.
 * Signed width/height products fit 32 bits; final coordinates narrow to signed sixteen bits.
 * @ghidraAddress USA: 0x800d8040
 */
void DrawTopLeftDiagonalScreenWipe(s32 progress, s32 red, s32 green, s32 blue, s32 colorCorner);

#endif
