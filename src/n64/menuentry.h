#ifndef XG1_MENUENTRY_H
#define XG1_MENUENTRY_H

#include "menu.h"
#include "ultratypes.h"

typedef struct MenuEntry MenuEntry;
typedef struct WavingArtworkPanel WavingArtworkPanel;

typedef s32 (*MenuEntryCallback)(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context);

/* Widget callbacks interpret the same storage according to their widget type. */
typedef union {
    s32 index;
    s32 *sliderValue;
    u8 *textBuffer;
} MenuEntryValue;

typedef union {
    u32 choiceCount;
    void (*applySliderValue)(s32 value);
    s32 textCursor;
    s32 trackIndex;
    s32 spriteIndex;
} MenuEntryOption;

typedef union {
    u32 textId;
    const u32 *choiceTextIds;
    WavingArtworkPanel *artwork;
    u32 scale; /* Uses unsigned 16.16 units. */
    s32 spriteIndex;
    s32 previousTextCursor;
} MenuEntryContent;

typedef union {
    u16 resourceHandle;
    u16 opacity;
    u16 cursorBlinkFrame;
} MenuEntryDisplay;

typedef union {
    u16 pendingChoice;
    u16 highlightOpacity;
    u16 textScrollOffset; /* Uses unsigned 12.4 pixel units. */
} MenuEntryTransition;

typedef union {
    u16 choiceFade;
    u16 panelTextId;
    u16 targetTextScrollOffset; /* Uses unsigned 12.4 pixel units. */
} MenuEntryFade;

struct MenuEntry {
    MenuEntryCallback callback;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    MenuEntryValue value;
    MenuEntryOption option;
    MenuEntryContent content;
    MenuEntryDisplay display;
    MenuEntryTransition transition;
    MenuEntryFade fade;
    u16 flags;
    /* Animated coordinates use signed 16.16 screen units. */
    s32 animatedX;
    s32 animatedY;
    s32 textScrollPosition;
};

enum {
    MENU_ENTRY_SELECTED = 1,
    MENU_ENTRY_DISABLED = 2,
    MENU_ENTRY_HIDDEN = 4,
    MENU_ENTRY_NOT_FOUND = -1
};

/**
 * Screen context is ignored; entry callbacks receive null.
 * @ghidraAddress USA: 0x8006fa28
 */
void RenderMenuEntryLayers(MenuEntry *entries, void *context);

enum { MENU_ENTRY_EVENT_RELEASE = 1 };

enum { MENU_ENTRY_DIRECTION_REJECTED = 0x7fffffff, MENU_ENTRY_OFF_AXIS_WEIGHT = 4 };

/**
 * Find the first selected entry before the null-callback terminator.
 * @param entries Readable terminated array; disabled and hidden flags do not affect lookup.
 * @return Zero-based first selected index, or MENU_ENTRY_NOT_FOUND when none is selected.
 * @pre The number of traversed entries fits signed 32 bits. No entry storage is modified.
 * @ghidraAddress USA: 0x8006f1f8
 */
s32 GetSelectedMenuEntryIndex(const MenuEntry *entries);

/** @ghidraAddress USA: 0x8006f230 */
void SelectMenuEntryByIndex(MenuEntry *entries, s32 index);

/**
 * Screen context is ignored; entry callbacks receive null.
 * @ghidraAddress USA: 0x8006f390
 */
void ReleaseMenuEntryCallbacks(MenuEntry *entries, void *context);

/**
 * Screen context is ignored; entry callbacks receive null.
 * @ghidraAddress USA: 0x8006f28c
 */
void InitializeMenuSelectionCallbacks(MenuEntry *entries, void *context);

/** @ghidraAddress USA: 0x8006f8c0 */
s32 UpdateMenuEntryInput(MenuEntry *entries, MenuControllerInput *input, s32 active);

/** @ghidraAddress USA: 0x8007033c */
s32 ScoreMenuCandidateUpRight(s32 x, s32 y, const MenuEntry *entry);

/** @ghidraAddress USA: 0x800703b8 */
s32 ScoreMenuCandidateUpLeft(s32 x, s32 y, const MenuEntry *entry);

/** @ghidraAddress USA: 0x80070434 */
s32 ScoreMenuCandidateDownRight(s32 x, s32 y, const MenuEntry *entry);

/** @ghidraAddress USA: 0x800704b0 */
s32 ScoreMenuCandidateDownLeft(s32 x, s32 y, const MenuEntry *entry);

/** @ghidraAddress USA: 0x8007052c */
s32 ScoreCardinalMenuCandidateRight(s32 x, s32 y, const MenuEntry *entry);

/** @ghidraAddress USA: 0x80070594 */
s32 ScoreCardinalMenuCandidateLeft(s32 x, s32 y, const MenuEntry *entry);

/** @ghidraAddress USA: 0x800705fc */
s32 ScoreCardinalMenuCandidateDown(s32 x, s32 y, const MenuEntry *entry);

/** @ghidraAddress USA: 0x80070664 */
s32 ScoreCardinalMenuCandidateUp(s32 x, s32 y, const MenuEntry *entry);

#endif
