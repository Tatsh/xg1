#ifndef XG1_N64_MENUSTACK_H
#define XG1_N64_MENUSTACK_H

/**
 * @file
 * Menu screen layer flags, screen callback types, and the update of the menu screen stack.
 */

#include "n64/frontend/menu.h"

/** Layer flags established by insertion, lifecycle, rendering, and focus consumers. */
enum {
    MENU_STACK_FOCUSED = 1, /*!< Previous focus result passed to update/render callbacks. */
    MENU_STACK_INITIALIZE_PENDING = 2 /*!< Initialise before ordinary updates or rendering. */
};

/** Screen initialisation or cleanup callback, invoked with the frontend input array.
 * @param input Four writable frontend controller records supplied by the menu framework.
 * @pre Initialisation preserves a valid executing index, adjusting it after insertions.
 */
typedef void MenuScreenLifecycleCallback(MenuControllerInput *input);
/** Screen update or render callback with the layer's sampled focus flag.
 * @param input Four frontend controller records supplied by the menu framework.
 * @param active One when the layer's focus bit was set before the callback; otherwise zero.
 * @pre Update preserves a valid executing index, adjusting it after stack changes.
 */
typedef void MenuScreenFrameCallback(MenuControllerInput *input, s32 active);

/**
 * Readable descriptor prefix through byte sixteen, not a full allocation type.
 * Native alignment can extend sizeof this view beyond the verified fields. Do not
 * allocate, copy, or stride descriptors with it. Trailing descriptor storage is unfinished.
 */
typedef struct {
    MenuScreenLifecycleCallback *initialize; /*!< Callback at zero, called for pending setup. */
    MenuScreenLifecycleCallback *release;    /*!< Callback at four, called before layer removal. */
    MenuScreenFrameCallback *update; /*!< Callback at eight, called when the interval expires. */
    MenuScreenFrameCallback *render; /*!< Callback at twelve, dispatched by the renderer. */
    u8 updateInterval; /*!< Unsigned update interval in calls; zero updates every eligible call. */
} MenuScreenLifecyclePrefix;

/**
 * Process pending lifecycle work, timed updates, and the final focus-bit refresh.
 * Initialisation has priority over removal and preloads the interval counter, making
 * an eligible new layer update during this call. Initialisation and update callbacks
 * can redirect the traversal through the executing index. Cleanup preserves the old
 * traversal index, decrements the current count, and compacts the following layers.
 * Removal decrements the focused index using an unsigned comparison, including negative sentinels.
 * Ordinary updates skip initialising or closing layers, but not removal-pending layers.
 * Input refresh runs only for an eligible layer with its previous focus bit set. The
 * executing index is published afterwards. Focus changes affect layer bits in the last pass.
 * @return One when the final stack count is nonzero; zero when no layer remains.
 * @pre The live count selects allocated layer storage and valid descriptor prefixes.
 * Invoked callbacks are nonnull and retain valid counts and resumed indices valid. Counter
 * and index arithmetic fit s32. Calls and callbacks are serialised on the menu worker.
 * @ghidraAddress USA: 0x8005ec5c
 */
s32 UpdateMenuScreenStack(void);

#endif
