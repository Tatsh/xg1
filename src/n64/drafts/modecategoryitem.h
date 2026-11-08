#ifndef XG1_N64_DRAFTS_MODECATEGORYITEM_H
#define XG1_N64_DRAFTS_MODECATEGORYITEM_H

#include "n64/drafts/modecategory.h"
#include "n64/gamesavestate.h"
#include "n64/menupanel.h"

/** Category callback events, animation endpoints, and decoration reset values. */
enum {
    MODE_CATEGORY_ITEM_INITIALISE =
        0,                         /*!< Initialise layout and reset this category's decorations. */
    MODE_CATEGORY_ITEM_UPDATE = 2, /*!< Animate the panel and update decorative sprites. */
    MODE_CATEGORY_ITEM_RENDER = 3, /*!< Render the panel and its decorations. */
    MODE_CATEGORY_ITEM_INPUT = 8,  /*!< Test the A and Start confirmation buttons. */
    MODE_CATEGORY_ITEM_ACCEPTED = 1,       /*!< Confirmation result returned during input events. */
    MODE_CATEGORY_ITEM_MODE_COUNT = 13,    /*!< Saved mode indices zero through twelve. */
    MODE_CATEGORY_ITEM_FIXED_SHIFT = 16,   /*!< Fraction bits in animated screen coordinates. */
    MODE_CATEGORY_ITEM_SCREEN_WIDTH = 320, /*!< Horizontal off-screen endpoint, in pixels. */
    MODE_CATEGORY_ITEM_SCREEN_HEIGHT = 240,   /*!< Vertical off-screen endpoint, in pixels. */
    MODE_CATEGORY_ITEM_SMALL_ENTRIES = 2,     /*!< First two entries start at the small scale. */
    MODE_CATEGORY_ITEM_SMALL_SCALE = 256,     /*!< Small unsigned 16.16 scale used while hiding. */
    MODE_CATEGORY_ITEM_LARGE_SCALE = 0x20000, /*!< Expanded unsigned 16.16 scale. */
    MODE_CATEGORY_ITEM_BASE_SCALE = 0xc000,   /*!< Collapsed scale before highlight contribution. */
    MODE_CATEGORY_ITEM_HIGHLIGHT_SCALE_STEP = 96, /*!< Scale increase per highlight opacity unit. */
    MODE_CATEGORY_ITEM_EXPANDED_X = 100,          /*!< Expanded category centre X, in pixels. */
    MODE_CATEGORY_ITEM_EXPANDED_Y = 105,          /*!< Expanded category centre Y, in pixels. */
    MODE_CATEGORY_ITEM_EXPANDED_OPACITY = 96,     /*!< Opacity of the expanded category panel. */
    MODE_CATEGORY_ITEM_FOREGROUND = 0x40,         /*!< Draw after entries without this flag. */
    MODE_CATEGORY_ITEM_FOREGROUND_THRESHOLD =
        128,                                    /*!< Foreground flag is set strictly above this. */
    MODE_CATEGORY_ITEM_INACTIVE_DECORATION = -1 /*!< Age of a decoration awaiting activation. */
};

/** Categories zero through three for all thirteen valid saved race-mode selectors.
 * Index twelve selects category three; the twelve ordinary item modes use indices zero to eleven.
 * @ghidraAddress USA: 0x8010c4b4
 */
extern const u8 g_abRaceModeCategories[MODE_CATEGORY_ITEM_MODE_COUNT];
/** Horizontal resting centres for category values zero through three, in whole pixels.
 * @ghidraAddress USA: 0x8010c8e4
 */
extern s32 g_anModeCategoryRestingX[MODE_CATEGORY_COUNT];
/** Vertical resting centres for category values zero through three, in whole pixels.
 * @ghidraAddress USA: 0x8010c8f4
 */
extern s32 g_anModeCategoryRestingY[MODE_CATEGORY_COUNT];

/** Advance, fade, or randomly activate the category's decorative sprites.
 * @param panel Unused panel argument supplied by the callback; may be null.
 * @param category Decoration-list index from zero through three.
 * @pre The selected decoration list ends with a negative sprite index. Sprite and random state
 * are initialised. This declaration does not establish complete helper reconstruction.
 * @ghidraAddress USA: 0x800dde58
 */
void UpdateModeCategoryDecorativeSprites(MenuEntry *panel, s32 category);

/**
 * Initialise, animate, render, or query input for one mode-category panel.
 * Initialisation clears the low four flag bits, selects the saved mode's category, restores table
 * coordinates, and starts panels at their index-selected screen corners and scales. Reset each
 * decoration's age and five float motion fields, preserving sprite index and opacity.
 * With a negative expanded category, expose the panel and animate its table position at full
 * opacity with highlight-dependent scale. The expanded panel moves to 100,105 at double scale
 * and opacity 96. Other panels become disabled, move off screen, and hide at zero opacity.
 * Update assigns the foreground flag according to highlight opacity strictly above 128, then
 * advances decorations. Render forwards to the panel renderer. Input accepts A or Start.
 * @param entries Writable array of 52-byte N64 menu entries.
 * @param index Entry and decoration-list index from zero through three.
 * @param event Callback event; unsupported events return zero without modifying entries.
 * @param buttons Controller mask examined only during input events.
 * @param context Unused callback context; may be null.
 * @return One for A or Start during input events, or zero otherwise.
 * @pre Initialisation and collapsed updates use category values zero through three. Saved mode
 * is zero through twelve. Decoration lists have readable negative-index sentinels.
 * Animation and rendering dependencies are initialised and preserve valid entry/list allocations.
 * @ghidraAddress USA: 0x800dec30
 */
s32 HandleModeCategoryMenuItem(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context);

#endif
