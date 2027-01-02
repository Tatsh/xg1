#ifndef XG1_N64_TRACKITEM_H
#define XG1_N64_TRACKITEM_H

/**
 * @file
 * Track-selection menu item and its placement and artwork parameters.
 */

#include "n64/frontend/trackcategory.h"

/** Track-item placement, artwork dimensions, and callback results. */
enum {
    TRACK_ITEM_NORMAL_COUNT = 12, /*!< Ordinary tracks preceding the extra-track record. */
    TRACK_ITEM_EXTRA_SELECTION_OFFSET =
        5,                          /*!< Alternate configured index for extra track twelve. */
    TRACK_ITEM_X = 240,             /*!< Ordinary track centre X, in pixels. */
    TRACK_ITEM_ROW_STEP = 60,       /*!< Vertical distance between the three track centres. */
    TRACK_ITEM_EXTRA_X = 250,       /*!< Extra track centre X, in pixels. */
    TRACK_ITEM_EXTRA_Y = 120,       /*!< Extra track centre Y, in pixels. */
    TRACK_ITEM_ARTWORK_WIDTH = 80,  /*!< Track artwork width, in pixels. */
    TRACK_ITEM_ARTWORK_HEIGHT = 48, /*!< Track artwork height, in pixels. */
    TRACK_ITEM_DRAW_MARQUEE = 1,    /*!< Enable track-panel marquee rendering. */
    TRACK_ITEM_NO_EXPANSION = -1,   /*!< Browse collapsed category entries. */
    TRACK_ITEM_ACCEPTED = 1, /*!< A or Start confirmation result, before other input handling. */
    TRACK_ITEM_COLLAPSED = 3 /*!< Result after returning from tracks to category selection. */
};

/**
 * Handle initialisation, animation, artwork, and input for one track item.
 * Ordinary tracks start hidden and disabled at X 240 and one of three rows. The extra track
 * starts at 250,120 and selects either configured index twelve or its alternate index seventeen.
 * An expanded category exposes its ordinary tracks. Other tracks animate off screen and become
 * hidden only after opacity becomes zero. Extra track twelve remains visible with no expansion.
 * Update increments the panel's scroll counter only while highlight opacity is nonzero, using
 * values after the animation callback. Drawing selects ordinary or extra artwork, supplies the
 * panel sprite, and omits the lock overlay when the track record is unlocked.
 * A or Start returns one immediately. Otherwise B or Z on an ordinary track collapses the
 * category, exposes all four category entries, selects entries matching the previous category,
 * and returns three. Other events and input return zero.
 * @param entries Writable menu-entry array with the original 52-byte N64 stride.
 * @param index Valid track-item index; ordinary items occupy 4..15 and the extra item is 16.
 * @param event Callback event from the TRACK_CATEGORY event constants.
 * @param buttons Controller button bits; confirmation takes precedence over category collapse.
 * @param context Unused callback argument; may be null.
 * @return Zero normally, one for confirmation, or three after category collapse.
 * @pre Track values used for rendering index the thirteen available records. The first four
 * entries are category items. Animation/rendering resources are initialised and callbacks
 * preserve valid entry storage. The scroll increment fits signed 32 bits.
 * @ghidraAddress USA: 0x800e1bfc
 */
s32 HandleTrackSelectionItem(MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context);

#endif
