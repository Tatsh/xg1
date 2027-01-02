#ifndef XG1_N64_BOTTOMRIGHTWIPE_H
#define XG1_N64_BOTTOMRIGHTWIPE_H

/**
 * @file
 * Vertex roles of the diagonal screen wipe anchored at the lower-right corner.
 */

#include "n64/transition/transitionpattern.h"

/** Vertex roles in the two complementary diagonal regions. */
enum {
    BOTTOM_RIGHT_WIPE_CORNER = 0,      /*!< Fixed lower-right screen corner. */
    BOTTOM_RIGHT_WIPE_BOTTOM_EDGE = 1, /*!< Moving point along the bottom edge. */
    BOTTOM_RIGHT_WIPE_RIGHT_EDGE = 2,  /*!< Moving point along the right edge. */
    BOTTOM_RIGHT_WIPE_TOP_RIGHT = 3,   /*!< Fixed upper-right screen corner. */
    BOTTOM_RIGHT_WIPE_BOTTOM_LEFT = 4, /*!< Fixed lower-left screen corner. */
    BOTTOM_RIGHT_WIPE_VERTEX_COUNT = 5 /*!< Complete vertices reserved for this wipe. */
};

#endif
