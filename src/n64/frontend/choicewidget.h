#ifndef XG1_N64_CHOICEWIDGET_H
#define XG1_N64_CHOICEWIDGET_H

/**
 * @file
 * Cycling-choice menu widget with a crossfade between the current and pending labels.
 */

#include "n64/frontend/menuentry.h"
#include "n64/libultra/include/io.h"
#include "n64/results/postraceresults.h"

/** Cycling-choice events, flags, fade units, and callback results. */
enum {
    CHOICE_WIDGET_INITIALIZE = 0, /*!< Copy current choice to pending choice and clear the fade. */
    CHOICE_WIDGET_UPDATE = 2,     /*!< Advance an active or newly requested crossfade. */
    CHOICE_WIDGET_TEXT = 6,       /*!< Draw the current label and any pending label. */
    CHOICE_WIDGET_INPUT = 8,      /*!< Apply forward or backward choice input. */
    CHOICE_WIDGET_LEFT_ALIGNED = 0x10, /*!< Use left alignment instead of centred text. */
    CHOICE_WIDGET_BOUNDED = 0x20, /*!< Reject directional input past either end; A still wraps. */
    CHOICE_WIDGET_FADE_STEP =
        16, /*!< Crossfade increment per update, stored as unsigned 16 bits. */
    CHOICE_WIDGET_FADE_END = 256,    /*!< Commit the pending choice at or above this fade value. */
    CHOICE_WIDGET_OPACITY_MAX = 255, /*!< Starting current-label fade weight. */
    CHOICE_WIDGET_DISABLED_DIVISOR = 3,   /*!< Divisor reducing disabled-label opacity. */
    CHOICE_WIDGET_OPACITY_DIVISOR = 256,  /*!< Divisor after multiplying by global text opacity. */
    CHOICE_WIDGET_HEIGHT_DIVISOR = 4,     /*!< Font height increment uses height divided by four. */
    CHOICE_WIDGET_BASELINE_NUMERATOR = 8, /*!< Entry-height multiplier for baseline displacement. */
    CHOICE_WIDGET_BASELINE_DIVISOR = 10,  /*!< Divisor for baseline displacement. */
    CHOICE_WIDGET_IDLE = 0,               /*!< No accepted input, or a non-input event. */
    CHOICE_WIDGET_BUSY = 1,   /*!< Input accepted while an earlier change is pending or fading. */
    CHOICE_WIDGET_CHANGED = 3 /*!< Pending choice changed, including endpoint wraparound. */
};

/** Current-label and pending-label font size, alignment, colour, opacity, region, and wide text.
 * The original command string is /zhmclrs.
 * @ghidraAddress USA: 0x8004c4ac
 */
extern const char g_szMenuCyclingChoiceTextFormat[9];

/** Handle a cycling menu choice with a sixteen-update label crossfade.
 * Initialisation narrows the current choice to 16 bits. Updates commit the pending choice when
 * the unsigned fade arrives at 256. Text rendering resolves the current label before reading
 * geometry and style, then rereads entry state after drawing before resolving a pending label.
 * Right, stick-right, and A have priority over left and stick-left. Bounded choices reject
 * directional endpoint changes, but A permits forward wraparound. Backward underflow uses
 * a signed 16-bit test after decrement. The input path compares pending choice with the low
 * sixteen bits of the current choice, while the update path compares the full current value.
 * @param entries Writable array of 52-byte N64 menu entries.
 * @param index Valid entry index in the array.
 * @param event Event from the CHOICE_WIDGET constants; unsupported events return zero.
 * @param buttons Input button and synthesised stick-direction bits.
 * @param context Callback context; unused by the original routine.
 * @return Zero for no change, one for input during an earlier change, or three after a change.
 * @pre Choice count and current/pending indices address readable localised text identifiers.
 * The graphics and font subsystems are initialised. Geometry and opacity arithmetic fit s32.
 * @ghidraAddress USA: 0x8006fe70
 */
s32 HandleMenuCyclingChoiceEvent(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context);

#endif
