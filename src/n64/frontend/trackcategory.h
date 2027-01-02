#ifndef XG1_N64_TRACKCATEGORY_H
#define XG1_N64_TRACKCATEGORY_H

/**
 * @file
 * Track-category menu item and the identifier of the expanded category.
 */

#include "n64/frontend/artworkpanel.h"
#include "n64/frontend/menupanel.h"
#include "n64/race/raceconfiguration.h"

/** Track-category callback events, layout, artwork, and selection results. */
enum {
    TRACK_CATEGORY_INITIALISE = 0,        /*!< Initialise category flags and animation fields. */
    TRACK_CATEGORY_UPDATE = 2,            /*!< Advance panel animation for the current expansion. */
    TRACK_CATEGORY_RENDER = 3,            /*!< Render the category artwork. */
    TRACK_CATEGORY_INPUT = 8,             /*!< Process A or Start confirmation. */
    TRACK_CATEGORY_COUNT = 4,             /*!< Category entries preceding the track entries. */
    TRACK_CATEGORY_ROW_ENTRIES = 2,       /*!< Entries per initial animation row. */
    TRACK_CATEGORY_MODE5_LOWER_RIGHT = 1, /*!< Lower-right category in mode five. */
    TRACK_CATEGORY_MODE5_LOWER_LEFT = 2,  /*!< Lower-left category in mode five. */
    TRACK_CATEGORY_MODE5_UPPER_RIGHT = 3, /*!< Upper-right category in mode five. */
    TRACK_CATEGORY_TRACKS = 3,            /*!< Track entries per category. */
    TRACK_CATEGORY_EXTRA_TRACK_BASE = 13, /*!< First extra track index in mode five. */
    TRACK_CATEGORY_LEFT = 100,            /*!< Left collapsed category centre, in pixels. */
    TRACK_CATEGORY_RIGHT = 220,           /*!< Right collapsed category centre, in pixels. */
    TRACK_CATEGORY_TOP = 75,              /*!< Upper collapsed category centre, in pixels. */
    TRACK_CATEGORY_BOTTOM = 165,          /*!< Lower collapsed category centre, in pixels. */
    TRACK_CATEGORY_EXPANDED_X = 125,      /*!< Expanded category centre X, in pixels. */
    TRACK_CATEGORY_EXPANDED_Y = 105,      /*!< Expanded category centre Y, in pixels. */
    TRACK_CATEGORY_SCREEN_WIDTH = 320,    /*!< Off-screen X coordinate in pixels. */
    TRACK_CATEGORY_SCREEN_HEIGHT = 240,   /*!< Off-screen Y coordinate in pixels. */
    TRACK_CATEGORY_FIXED_SHIFT = 16,      /*!< Fraction bits in animated coordinates. */
    TRACK_CATEGORY_SMALL_SCALE = 256,     /*!< Minimum initial or closing scale, in 16.16 units. */
    TRACK_CATEGORY_LARGE_SCALE = 0x40000, /*!< Initial lower-row scale, in 16.16 units. */
    TRACK_CATEGORY_EXPANDED_SCALE = 0x20000, /*!< Expanded scale, in 16.16 units. */
    TRACK_CATEGORY_EXPANDED_OPACITY = 96,    /*!< Expanded background opacity. */
    TRACK_CATEGORY_ARTWORK_WIDTH = 96,       /*!< Category artwork width, in pixels. */
    TRACK_CATEGORY_ARTWORK_HEIGHT = 64,      /*!< Category artwork height, in pixels. */
    TRACK_CATEGORY_NO_OVERLAY = -1,          /*!< Omit the overlay sprite. */
    TRACK_CATEGORY_ACCEPTED = 1,             /*!< Mode-five confirmation result. */
    TRACK_CATEGORY_OPENED = 3 /*!< Result after selecting a category's three track entries. */
};

/**
 * Expanded category identifier, or a negative value while browsing collapsed categories.
 * @ghidraAddress USA: 0x8017a9f4
 */
extern s32 g_nExpandedTrackCategory;

/**
 * Handle initialisation, animation, drawing, and confirmation of one track category.
 * Mode five uses its alternate category arrangement and accepts confirmation immediately.
 * Other modes expose the category's three track entries, selecting the configured track or
 * falling back to the first entry. Unsupported events return zero without changing storage.
 * @param entries Writable category and track-entry array, with the original 52-byte N64 stride.
 * @param index Valid category entry index, normally zero through three.
 * @param event Callback event from the TRACK_CATEGORY constants.
 * @param buttons Controller buttons; A and Start confirm an input event.
 * @param context Retained callback argument; the original routine does not read it.
 * @return Zero normally, one for mode-five confirmation, or three after exposing track entries.
 * @pre Category values are zero through three. Array storage includes entries 0..15.
 * Animation and rendering dependencies are initialised and graphics buffers have sufficient space.
 * @ghidraAddress USA: 0x800e1654
 */
s32 HandleTrackCategoryMenuItem(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context);

#endif
