#ifndef XG1_N64_MODECATEGORYITEM_H
#define XG1_N64_MODECATEGORYITEM_H

/**
 * @file
 * Race-mode category menu item, its resting positions, and its decorative sprite animation.
 */

#include "n64/frontend/menupanel.h"
#include "n64/frontend/modecategory.h"
#include "n64/save/gamesavestate.h"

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
extern u8 g_abRaceModeCategories[MODE_CATEGORY_ITEM_MODE_COUNT];
/** Horizontal resting centres for category values zero through three, in whole pixels.
 * @ghidraAddress USA: 0x8010c8e4
 */
extern s32 g_anModeCategoryRestingX[MODE_CATEGORY_COUNT];
/** Vertical resting centres for category values zero through three, in whole pixels.
 * @ghidraAddress USA: 0x8010c8f4
 */
extern s32 g_anModeCategoryRestingY[MODE_CATEGORY_COUNT];

/** Double-precision velocity increment, exactly the stored representation of 0.005.
 * @ghidraAddress USA: 0x8009e1f0
 */
extern const f64 g_dModeDecorationVelocityStep;
/** Velocity multiplier, exactly eight, before truncation towards zero.
 * @ghidraAddress USA: 0x8009e1f8
 */
extern const f32 g_flModeDecorationVelocityGrid;
/** Double-precision inverse velocity multiplier, exactly one eighth.
 * @ghidraAddress USA: 0x8009e200
 */
extern const f64 g_dModeDecorationVelocityGridInverse;
/** Initial translation multiplier, exactly 128, applied to negated velocity.
 * @ghidraAddress USA: 0x8009e208
 */
extern const f32 g_flModeDecorationStartDistance;
/** Double-precision random scale increment, exactly 0.0037593984962406017 as stored.
 * @ghidraAddress USA: 0x8009e210
 */
extern const f64 g_dModeDecorationScaleStep;
/** Minimum activated scale, exactly three quarters.
 * @ghidraAddress USA: 0x8009e218
 */
extern const f64 g_dModeDecorationMinimumScale;

/** Advance, fade, or randomly activate the category's decorative sprites.
 * Advance every active sprite before considering activation. Age increments, motion uses
 * single-precision additions, and opacity rises by two to 254 at ages 127 and 128, then falls.
 * A sprite arriving at age 255 becomes inactive but still contributes to this update's active
 * count. Two or more active sprites prevent activation; one permits a three-in-two-hundred
 * random trial. With zero active sprites, always try one randomly selected list entry.
 * An already active selected entry is not replaced and does not trigger another selection.
 * Activation resets age and opacity, independently selects velocity components in steps of
 * 0.005, and truncates each towards zero to an eighth-pixel grid. Initial position is negative
 * velocity times 128. Scale is a random value below 200 times the stored scale step, plus 0.75.
 * The decoration table is reread after random selection; the selected record then remains
 * cached across subsequent random calls. Age arithmetic wraps with the N64 compiler.
 * @param panel Unused panel argument supplied by the callback; may be null.
 * @param category Decoration-list index from zero through three.
 * @pre The selected writable list has at least one entry and a negative-index sentinel, and its
 * entry count fits a positive signed sixteen-bit random bound. Sprite and random state are
 * initialised. Random calls preserve the selected record allocation and return values within
 * their supplied bounds. Existing finite motion values fit the floating-point format.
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
