#ifndef XG1_N64_RACEDIFFICULTYITEM_H
#define XG1_N64_RACEDIFFICULTYITEM_H

/**
 * @file
 * Race-difficulty menu item and its placement, animation, and artwork parameters.
 */

#include "n64/frontend/racemodeselection.h"

/** Difficulty-panel placement, animation units, artwork dimensions, and callback results. */
enum {
    RACE_DIFFICULTY_OPTION_COUNT = 3,    /*!< Selectors in the difficulty chooser. */
    RACE_DIFFICULTY_BASE_X = 98,         /*!< First panel centre X in whole pixels. */
    RACE_DIFFICULTY_BASE_Y = 60,         /*!< First panel centre Y in whole pixels. */
    RACE_DIFFICULTY_X_STEP = 70,         /*!< Horizontal distance between panel centres. */
    RACE_DIFFICULTY_Y_STEP = 48,         /*!< Vertical distance between panel centres. */
    RACE_DIFFICULTY_CLOSED_X = 160,      /*!< Collapsed panel centre X in whole pixels. */
    RACE_DIFFICULTY_CLOSED_Y = 120,      /*!< Collapsed panel centre Y in whole pixels. */
    RACE_DIFFICULTY_FIXED_SHIFT = 16,    /*!< Fraction bits in animated panel coordinates. */
    RACE_DIFFICULTY_CLOSED_SCALE = 256,  /*!< Collapsed scale in unsigned 16.16 units. */
    RACE_DIFFICULTY_ARTWORK_WIDTH = 112, /*!< Unscaled artwork width in pixels. */
    RACE_DIFFICULTY_ARTWORK_HEIGHT = 32, /*!< Unscaled artwork height in pixels. */
    RACE_DIFFICULTY_NO_OVERLAY = -1,     /*!< Omit the optional artwork overlay sprite. */
    RACE_DIFFICULTY_DRAW_BACKGROUND = 1, /*!< Draw the panel background. */
    RACE_DIFFICULTY_ACCEPTED = 1         /*!< A or Start confirmation was offered. */
};

/** Initialise, animate, render, or query confirmation for a race difficulty choice.
 * Initialisation selects the collapsed centre and scale, clears dimensions and fade weights,
 * sets disabled/hidden flags, clears selection/animation flags, and derives resting coordinates
 * from the signed selector remainder modulo three. Other fields remain unchanged.
 * In difficulty view four, expose the panel and animate to its resting position at full scale
 * and opacity, using its current selected bit. Other views disable and deselect the panel,
 * animate towards the collapsed centre at zero opacity, and hide it when the updated opacity
 * is zero. Animation callback changes to flags and opacity remain visible.
 * Geometry rendering forwards shared artwork handles without a lock overlay or marquee.
 * @param entries Writable complete menu-entry array with the original 52-byte N64 stride.
 * @param index Valid zero-based descriptor index, normally sixteen through eighteen.
 * @param event Widget callback event; unsupported events return zero without modification.
 * @param buttons Controller mask examined only during MENU_ENTRY_EVENT_INPUT.
 * @param context Unused callback context; may be null.
 * @return One for A or Start during an input event, or zero otherwise.
 * @pre Selected entry is readable for every event and writable for initialisation, updates,
 * or geometry rendering.
 * Normal selectors are zero through two. Drawing and animation services are initialised and
 * preserve entry storage. Shared state and entries are disjoint and accessed serially.
 * @ghidraAddress USA: 0x800df418
 */
s32 HandleRaceDifficultyMenuItem(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context);

#endif
