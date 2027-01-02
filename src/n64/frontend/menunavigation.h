#ifndef XG1_N64_MENUNAVIGATION_H
#define XG1_N64_MENUNAVIGATION_H

/**
 * @file
 * Directional movement of menu focus and its navigation sound parameters.
 */

#include "n64/frontend/menuentry.h"

/** Navigation sound gain and horizontal panning conversion. */
enum {
    MENU_NAVIGATION_SOUND_VOLUME = 0xa000, /*!< Gain of five eighths in unsigned 16.16 units. */
    MENU_NAVIGATION_SCREEN_WIDTH = 320,    /*!< Width used for entry-centre panning, in pixels. */
    MENU_NAVIGATION_PAN_SPAN = 63,         /*!< Pan increase across the nominal screen width. */
    MENU_NAVIGATION_PAN_OFFSET = 32,       /*!< Pan at horizontal centre coordinate zero. */
    MENU_NAVIGATION_PAN_MAXIMUM = 127      /*!< Largest sound pan after signed clamping. */
};

/**
 * Move menu focus to the lowest-scoring eligible entry in the requested direction.
 * Use the first selected entry as the origin, or entry zero if no entry is selected. Physical
 * pad and synthetic stick diagonals are detected separately, in up-left, down-left, up-right,
 * down-right order. Cardinal tests then accept either source, in up, down, left, right order.
 * Selected or disabled entries cannot become candidates; hidden entries remain eligible.
 * Strictly lower signed scores replace the current best; ties preserve the first candidate.
 * No candidate or no direction preserves every entry. A winner triggers the navigation sound
 * before clearing the origin's selected bit and setting the winner's bit. Other selected
 * entries are preserved. Sound pan uses the winner's fresh X centre times 63 divided by 320,
 * plus 32, clamped to zero through 127. Half-size and pan division truncate towards zero.
 * @param entries Writable array terminated by an entry with a null callback. Entry zero must
 * be readable even for an empty array. Widget callbacks are not invoked.
 * @param buttons Physical pad bits augmented by the MENU_STICK direction bits.
 * @pre Coordinates, half-size additions, centre-times-63, and scorer intermediates fit signed
 * 32-bit arithmetic. The synchronous sound service may change flags; flag updates use the
 * post-sound halfwords. Array storage remains valid throughout the call.
 * @ghidraAddress USA: 0x8006f5e4
 */
void MoveMenuSelectionByDirection(MenuEntry *entries, u32 buttons);

#endif
