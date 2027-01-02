#ifndef XG1_N64_RACEMODEITEM_H
#define XG1_N64_RACEMODEITEM_H

/**
 * @file
 * Race-mode menu item, its diagonal layout table, and its animation and artwork parameters.
 */

#include "n64/frontend/artworkpanel.h"
#include "n64/frontend/menupanel.h"
#include "n64/frontend/modeselection.h"

/** Race-mode item events, animation coordinates, artwork dimensions, and callback results. */
enum {
    RACE_MODE_ITEM_INITIALISE = 0, /*!< Initialise the item flags, dimensions, and animation. */
    RACE_MODE_ITEM_UPDATE = 2,     /*!< Animate according to the expanded mode category. */
    RACE_MODE_ITEM_RENDER = 3,     /*!< Draw artwork and an availability-dependent lock overlay. */
    RACE_MODE_ITEM_INPUT = 8,      /*!< Test A or Start confirmation. */
    RACE_MODE_ITEM_ROWS = 3,       /*!< Positions per diagonal group of item centres. */
    RACE_MODE_ITEM_BASE_X = 190,   /*!< First group centre X, in pixels. */
    RACE_MODE_ITEM_BASE_Y = 60,    /*!< First row centre Y, in pixels. */
    RACE_MODE_ITEM_COLUMN_STEP = 128,   /*!< Horizontal distance subtracted for the second group. */
    RACE_MODE_ITEM_ROW_X_STEP = 24,     /*!< Horizontal displacement per diagonal row, in pixels. */
    RACE_MODE_ITEM_ROW_Y_STEP = 48,     /*!< Vertical displacement per diagonal row, in pixels. */
    RACE_MODE_ITEM_ENTRY_X_LOW = 96,    /*!< Low initial or closing X coordinate, in pixels. */
    RACE_MODE_ITEM_ENTRY_X_HIGH = 224,  /*!< High initial or closing X coordinate, in pixels. */
    RACE_MODE_ITEM_ENTRY_Y_LOW = 72,    /*!< Low initial or closing Y coordinate, in pixels. */
    RACE_MODE_ITEM_ENTRY_Y_HIGH = 168,  /*!< High initial or closing Y coordinate, in pixels. */
    RACE_MODE_ITEM_FIXED_SHIFT = 16,    /*!< Fraction bits in panel coordinates. */
    RACE_MODE_ITEM_CLOSED_SCALE = 256,  /*!< Initial and closing scale, in unsigned 16.16 units. */
    RACE_MODE_ITEM_SCROLL_START = 20,   /*!< Scroll frame restored when no highlight is visible. */
    RACE_MODE_ITEM_ARTWORK_WIDTH = 112, /*!< Artwork width, in pixels. */
    RACE_MODE_ITEM_ARTWORK_HEIGHT = 32, /*!< Artwork height, in pixels. */
    RACE_MODE_ITEM_NO_OVERLAY = -1,     /*!< Omit the lock overlay for available modes. */
    RACE_MODE_ITEM_LOCK_OVERLAY = 0,    /*!< Lock sprite index for unavailable modes. */
    RACE_MODE_ITEM_DRAW_BACKGROUND = 1, /*!< Enable the artwork panel background. */
    RACE_MODE_ITEM_LOCKED_SERIES_COUNT = 2, /*!< Consecutive progression modes with unlock flags. */
    RACE_MODE_ITEM_ACCEPTED = 1             /*!< A or Start was pressed during an input event. */
};

/**
 * Diagonal layout position, from zero through five, for each of the twelve selectable modes.
 * @ghidraAddress USA: 0x8010c4c4
 */
extern const u8 g_abRaceModeItemPositions[GAME_SAVE_MAX_RACE_MODE];

/**
 * Initialise, animate, render, or query input for one race-mode item.
 * Items start disabled and hidden. Expanding their category enables and exposes them;
 * other categories animate towards small transparent panels and hide after opacity becomes zero.
 * The scroll frame increments while highlight opacity is nonzero, otherwise resets to twenty.
 * Rendering uses live series unlocks and saved progression/tournament resume availability.
 * The input event returns one when A or Start is pressed, and zero otherwise.
 * @param entries Writable menu-entry array with the original 52-byte N64 stride.
 * @param index Valid item index; its value indexes the twelve mode-category and position entries.
 * @param event Event from the RACE_MODE_ITEM constants; unsupported events return zero.
 * @param buttons Controller button mask examined only by the input event.
 * @param context Unused callback context; may be null.
 * @return One for A or Start during an input event; zero otherwise.
 * @pre Menu globals and artwork resources are initialised. Animation and drawing callbacks
 * preserve entry storage. Highlighted scroll increments fit signed 32 bits.
 * @ghidraAddress USA: 0x800df004
 */
s32 HandleRaceModeMenuItem(MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context);

#endif
