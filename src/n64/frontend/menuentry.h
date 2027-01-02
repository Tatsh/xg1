#ifndef XG1_MENUENTRY_H
#define XG1_MENUENTRY_H

/**
 * @file
 * Menu widget descriptors, their callback events, and the routines that select, render, and
 * score entries for directional navigation.
 */

#include "n64/frontend/menu.h"
#include "ultratypes.h"

/** Menu widget descriptor with a 52-byte N64 stride. */
typedef struct MenuEntry MenuEntry;
/** Waving artwork state referenced by artwork widgets. */
typedef struct WavingArtworkPanel WavingArtworkPanel;

/** Dispatch a widget event using the selected entry's interpretation of union storage.
 * @param entries Writable descriptor array that includes the selected entry.
 * @param index Valid zero-based entry index.
 * @param event Initialisation, release, update, rendering, or input event identifier.
 * @param buttons Button and synthesised stick bits for input events; zero for rendering.
 * @param context Event context; rendering, initialisation, and release pass null.
 * @return Widget-specific event result; rendering and release ignore the result.
 */
typedef s32 (*MenuEntryCallback)(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context);

/** Widget-specific current selector, slider binding, or editable text storage. */
typedef union {
    s32 index;        /*!< Current choice or artwork selector. */
    s32 *sliderValue; /*!< Writable slider value using the slider callback's fixed-point units. */
    u8 *textBuffer;   /*!< Writable terminated byte string for text-entry widgets. */
} MenuEntryValue;

/** Widget-specific choice capacity, slider notification, or entry selection. */
typedef union {
    u32 choiceCount;                     /*!< Number of valid choices for a cycling widget. */
    void (*applySliderValue)(s32 value); /*!< Slider change callback receiving the stored value. */
    s32 textCursor;                      /*!< Current editable text cursor index. */
    s32 trackIndex;                      /*!< Track identifier used by track widgets. */
    s32 spriteIndex;                     /*!< Sprite frame selected by sprite widgets. */
} MenuEntryOption;

/** Widget-specific text, relocated artwork, scaling, or previous selection. */
typedef union {
    u32 textId;                  /*!< Localised text identifier. */
    const u32 *choiceTextIds;    /*!< Readable text identifiers indexed by current choice. */
    WavingArtworkPanel *artwork; /*!< Initialised artwork panel managed by the widget. */
    u32 scale;                   /*!< Sprite scale in unsigned 16.16 units. */
    s32 spriteIndex;             /*!< Sprite frame selected by the widget. */
    s32 previousTextCursor;      /*!< Previous editable cursor index for movement detection. */
} MenuEntryContent;

/** Widget-specific resource ownership, fade weight, or cursor blink state. */
typedef union {
    u16 resourceHandle;   /*!< Movable resource handle the widget releases. */
    u16 opacity;          /*!< Widget opacity in its callback's fade units. */
    u16 cursorBlinkFrame; /*!< Frame count used by the text-field caret. */
} MenuEntryDisplay;

/** Widget-specific pending choice, highlight weight, or current text offset. */
typedef union {
    u16 pendingChoice;    /*!< Choice committed after the current crossfade. */
    u16 highlightOpacity; /*!< Highlight opacity used by the widget callback. */
    u16 textScrollOffset; /*!< Current horizontal text offset in unsigned 12.4 pixel units. */
} MenuEntryTransition;

/** Widget-specific choice fade, artwork label, or requested text offset. */
typedef union {
    u16 choiceFade;             /*!< Current cycling-choice crossfade weight. */
    u16 panelTextId;            /*!< Localised text identifier displayed by the panel. */
    u16 targetTextScrollOffset; /*!< Requested horizontal offset in unsigned 12.4 pixel units. */
} MenuEntryFade;

/** Complete widget descriptor; a null callback terminates descriptor arrays.
 * Union interpretation and additional flag bits depend on the widget callback.
 */
struct MenuEntry {
    MenuEntryCallback callback;     /*!< Event handler, or null at the array terminator. */
    s32 x;                          /*!< Horizontal widget position in screen pixels. */
    s32 y;                          /*!< Vertical widget position in screen pixels. */
    s32 width;                      /*!< Widget width in screen pixels. */
    s32 height;                     /*!< Widget height in screen pixels. */
    MenuEntryValue value;           /*!< Current value, slider binding, or text buffer. */
    MenuEntryOption option;         /*!< Choice capacity, notifier, or cursor/frame selection. */
    MenuEntryContent content;       /*!< Text, artwork, or callback-specific selection state. */
    MenuEntryDisplay display;       /*!< Resource handle, opacity, or blink state. */
    MenuEntryTransition transition; /*!< Pending choice, highlight weight, or text offset. */
    MenuEntryFade fade;             /*!< Fade weight, panel label, or requested offset. */
    u16 flags;                      /*!< Shared selection/render flags plus widget-specific bits. */
    s32 animatedX;                  /*!< Animated horizontal coordinate in signed 16.16 units. */
    s32 animatedY;                  /*!< Animated vertical coordinate in signed 16.16 units. */
    s32 textScrollPosition;         /*!< Artwork label scroll timer, advanced while highlighted. */
};

/** Shared selection flags, render-layer flag, and failed-lookup result. */
enum {
    MENU_ENTRY_SELECTED = 1,      /*!< Current selection; does not suppress rendering. */
    MENU_ENTRY_DISABLED = 2,      /*!< Excluded from directional candidates; still rendered. */
    MENU_ENTRY_HIDDEN = 4,        /*!< Suppress every rendering callback phase. */
    MENU_ENTRY_FOREGROUND = 0x40, /*!< Draw in the second complete rendering layer. */
    MENU_ENTRY_NOT_FOUND = -1     /*!< No selected entry before the terminator. */
};

/**
 * Render background entries followed by foreground entries through five callback phases.
 * Each layer dispatches geometry, sprites, rectangle text, quadrilateral text at depth zero,
 * and overlays, in that order. Sprite and font begin/end calls run even for an empty array.
 * Hidden entries are skipped; disabled and selected flags do not suppress rendering. Reread
 * each entry's flags and callback on every traversal. Callback changes therefore affect later
 * phases.
 * @param entries Writable array of 52-byte entries ending with a null callback.
 * @param context Unused screen context; every entry callback receives null instead.
 * @pre Callbacks preserve a readable terminated array and callable current entries. The graphics,
 * sprite, and font services are initialised with sufficient command storage. Traversed entry
 * indices fit s32. Callback results are ignored; button bits and callback context are zero.
 * @ghidraAddress USA: 0x8006fa28
 */
void RenderMenuEntryLayers(MenuEntry *entries, void *context);

/** Ordered render callback phases and the number of complete rendering layers. */
enum {
    MENU_ENTRY_EVENT_GEOMETRY = 3,       /*!< General geometry before sprite rendering begins. */
    MENU_ENTRY_EVENT_SPRITES = 4,        /*!< Sprite drawing between sprite begin/end calls. */
    MENU_ENTRY_EVENT_QUAD_TEXT = 5,      /*!< Textured font quadrilaterals at depth zero. */
    MENU_ENTRY_EVENT_RECTANGLE_TEXT = 6, /*!< Font rectangles before switching to quadrilaterals. */
    MENU_ENTRY_EVENT_OVERLAY = 7,        /*!< Final overlays after ending font rendering. */
    MENU_ENTRY_RENDER_LAYER_COUNT = 2    /*!< Background layer followed by foreground layer. */
};

/** Non-rendering widget callback events. */
enum {
    MENU_ENTRY_EVENT_INITIALIZE = 0,   /*!< Initialise widget geometry, state, and resources. */
    MENU_ENTRY_EVENT_RELEASE = 1,      /*!< Request each widget to release its resources. */
    MENU_ENTRY_EVENT_UPDATE = 2,       /*!< Advance widget animation and state. */
    MENU_ENTRY_EVENT_INPUT = 8,        /*!< Offer newly pressed controller bits. */
    MENU_ENTRY_EVENT_REPEAT_INPUT = 9, /*!< Offer repeated controller bits. */
    MENU_ENTRY_EVENT_HELD_INPUT = 10   /*!< Offer controller bits that are down. */
};

/** Candidate rejection score and off-axis distance multiplier. */
enum {
    MENU_ENTRY_DIRECTION_REJECTED = 0x7fffffff, /*!< Candidate fails the directional test. */
    MENU_ENTRY_OFF_AXIS_WEIGHT = 4 /*!< Additional penalty for off-axis centre distance. */
};

/**
 * Find the first selected entry before the null-callback terminator.
 * @param entries Readable terminated array; disabled and hidden flags do not affect lookup.
 * @return Zero-based first selected index, or MENU_ENTRY_NOT_FOUND when none is selected.
 * @pre The number of traversed entries fits signed 32 bits. No entry storage is modified.
 * @ghidraAddress USA: 0x8006f1f8
 */
s32 GetSelectedMenuEntryIndex(const MenuEntry *entries);

/** Clear every selected bit, then select the requested entry when its index is nonnegative.
 * @param entries Writable null-callback-terminated descriptor array.
 * @param index Entry index to select, or a negative value to clear selection only.
 * @pre A nonnegative index addresses writable entry storage; no bounds check is performed.
 * @ghidraAddress USA: 0x8006f230
 */
void SelectMenuEntryByIndex(MenuEntry *entries, s32 index);

/**
 * Dispatch release to every entry before the null-callback terminator.
 * @param entries Readable terminated array whose callbacks may release the storage they allocated.
 * @param context Unused screen context; callbacks receive null context and zero button bits.
 * @pre Callbacks preserve a readable terminated descriptor array. Results are ignored.
 * @ghidraAddress USA: 0x8006f390
 */
void ReleaseMenuEntryCallbacks(MenuEntry *entries, void *context);

/**
 * Initialise every widget and retain at most the first selected entry.
 * If no entry is selected after the callbacks, select the first entry without the disabled flag.
 * Hidden flags do not affect the fallback search.
 * @param entries Writable null-callback-terminated descriptor array.
 * @param context Unused screen context; callbacks receive null context and zero button bits.
 * @pre Callbacks preserve a readable terminated array. Traversed indices fit s32.
 * @ghidraAddress USA: 0x8006f28c
 */
void InitializeMenuSelectionCallbacks(MenuEntry *entries, void *context);

/** Dispatch input for selected widgets and update every traversed widget.
 * @param entries Writable null-callback-terminated descriptor array.
 * @param input Controller-state array indexed by the global active controller.
 * @param active Nonzero permits selected-widget input and final directional navigation.
 * @return Entry index when a callback consumes the event, or minus one otherwise.
 * @pre Global active controller addresses the input array; callbacks preserve terminated entries.
 * Input dispatch may consume pressed, repeated, and down bits. Inactive calls still send updates.
 * @ghidraAddress USA: 0x8006f8c0
 */
s32 UpdateMenuEntryInput(MenuEntry *entries, MenuControllerInput *input, s32 active);

/** Score a candidate in the upper-right diagonal using centre distance and off-axis penalty.
 * @param x Horizontal origin in screen pixels.
 * @param y Vertical origin in screen pixels.
 * @param entry Readable candidate geometry.
 * @return Directional score, or MENU_ENTRY_DIRECTION_REJECTED outside the tested region.
 * @ghidraAddress USA: 0x8007033c
 */
s32 ScoreMenuCandidateUpRight(s32 x, s32 y, const MenuEntry *entry);

/** Score a candidate in the upper-left diagonal using centre distance and off-axis penalty.
 * @param x Horizontal origin in screen pixels.
 * @param y Vertical origin in screen pixels.
 * @param entry Readable candidate geometry.
 * @return Directional score, or MENU_ENTRY_DIRECTION_REJECTED outside the tested region.
 * @ghidraAddress USA: 0x800703b8
 */
s32 ScoreMenuCandidateUpLeft(s32 x, s32 y, const MenuEntry *entry);

/** Score a candidate in the lower-right diagonal using centre distance and off-axis penalty.
 * @param x Horizontal origin in screen pixels.
 * @param y Vertical origin in screen pixels.
 * @param entry Readable candidate geometry.
 * @return Directional score, or MENU_ENTRY_DIRECTION_REJECTED outside the tested region.
 * @ghidraAddress USA: 0x80070434
 */
s32 ScoreMenuCandidateDownRight(s32 x, s32 y, const MenuEntry *entry);

/** Score a candidate in the lower-left diagonal using centre distance and off-axis penalty.
 * @param x Horizontal origin in screen pixels.
 * @param y Vertical origin in screen pixels.
 * @param entry Readable candidate geometry.
 * @return Directional score, or MENU_ENTRY_DIRECTION_REJECTED outside the tested region.
 * @ghidraAddress USA: 0x800704b0
 */
s32 ScoreMenuCandidateDownLeft(s32 x, s32 y, const MenuEntry *entry);

/** Score a candidate with its centre strictly right of the origin.
 * @param x Horizontal origin in screen pixels.
 * @param y Vertical origin in screen pixels.
 * @param entry Readable candidate geometry.
 * @return Forward distance plus weighted vertical distance, or MENU_ENTRY_DIRECTION_REJECTED.
 * @ghidraAddress USA: 0x8007052c
 */
s32 ScoreCardinalMenuCandidateRight(s32 x, s32 y, const MenuEntry *entry);

/** Score a candidate with its centre strictly left of the origin.
 * @param x Horizontal origin in screen pixels.
 * @param y Vertical origin in screen pixels.
 * @param entry Readable candidate geometry.
 * @return Forward distance plus weighted vertical distance, or MENU_ENTRY_DIRECTION_REJECTED.
 * @ghidraAddress USA: 0x80070594
 */
s32 ScoreCardinalMenuCandidateLeft(s32 x, s32 y, const MenuEntry *entry);

/** Score a candidate with its centre strictly below the origin.
 * @param x Horizontal origin in screen pixels.
 * @param y Vertical origin in screen pixels.
 * @param entry Readable candidate geometry.
 * @return Forward distance plus weighted horizontal distance, or MENU_ENTRY_DIRECTION_REJECTED.
 * @ghidraAddress USA: 0x800705fc
 */
s32 ScoreCardinalMenuCandidateDown(s32 x, s32 y, const MenuEntry *entry);

/** Score a candidate with its centre strictly above the origin.
 * @param x Horizontal origin in screen pixels.
 * @param y Vertical origin in screen pixels.
 * @param entry Readable candidate geometry.
 * @return Forward distance plus weighted horizontal distance, or MENU_ENTRY_DIRECTION_REJECTED.
 * @ghidraAddress USA: 0x80070664
 */
s32 ScoreCardinalMenuCandidateUp(s32 x, s32 y, const MenuEntry *entry);

#endif
