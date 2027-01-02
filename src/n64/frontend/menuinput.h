#ifndef XG1_N64_MENUINPUT_H
#define XG1_N64_MENUINPUT_H

/**
 * @file
 * Conversion of scheduler pad snapshots into frontend controller state and repeat events.
 */

#include "n64/frontend/menu.h"

/** Stick conversion and frontend input timing, measured in calls to the input updater. */
enum {
    MENU_INPUT_STICK_SCALE = 256,    /*!< Signed raw stick multiplier before integer division. */
    MENU_INPUT_STICK_DIVISOR = 160,  /*!< Stick conversion divisor; truncation is towards zero. */
    MENU_INPUT_STICK_DEAD_ZONE = 24, /*!< Converted magnitudes below this become zero. */
    MENU_INPUT_DIRECTION_SLOPE_DIVISOR = 2, /*!< Strict half-magnitude directional threshold. */
    MENU_INPUT_STICK_BUTTONS = 0xf0000,     /*!< Mask of the four synthetic stick directions. */
    MENU_INPUT_STICK_EDGE_DELAY = 12,     /*!< Subsequent calls suppressing new synthetic edges. */
    MENU_INPUT_REPEAT_INITIAL_DELAY = 22, /*!< Repeat delay after an unsuppressed new edge. */
    MENU_INPUT_REPEAT_INTERVAL = 5,       /*!< Repeat delay after each repeat emission. */
    MENU_INPUT_PAK_REQUEST_CAPTURE_UPDATE = 4 /*!< Update count capturing Start per port. */
};

/** Convert four scheduler pad snapshots into frontend controller state and repeat events.
 * Any pad error clears connected, heldButtons, and converted axes. Valid pads scale both axes
 * by 256/160 with truncation towards zero, negate Y, and zero magnitudes below 24. X contributes
 * left/right and Y contributes up/down when strictly beyond half the other axis magnitude.
 * Synthetic directions augment the physical button mask. New edges compare heldButtons with
 * previousButtons; a positive stickRepeatTicks suppresses only synthetic edges and decrements on
 * every call, including disconnected calls. An allowed synthetic edge starts twelve suppressed
 * calls. Any remaining new edge resets repeatTicks to 22 and copies heldButtons to
 * repeatedButtons. Otherwise nonzero heldButtons decrement the counter with 32-bit wrapping and
 * are copied when the counter is nonpositive, then the counter reloads five. Zero heldButtons
 * clear repeat output and its counter. previousButtons always receives heldButtons before edge
 * suppression. A nonnegative controller override is copied verbatim; otherwise the first port
 * with nonzero heldButtons becomes active, with port zero as the idle fallback. Increment the
 * update count with 32-bit wrapping. Exactly count four captures Start flags for Controller Pak
 * requests; every other update preserves those four flags.
 * @pre Four scheduler pad snapshots and four frontend input records are initialised.
 * Counter storage uses the verified 32-bit signed representation. No external storage overlaps
 * those arrays or the override, active port, update count, and four request bytes.
 * @ghidraAddress USA: 0x8005e95c
 */
void UpdateMenuControllerInput(void);

#endif
