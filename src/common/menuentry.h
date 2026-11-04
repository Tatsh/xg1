#ifndef XG1_MENUENTRY_H
#define XG1_MENUENTRY_H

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

enum { MENU_ENTRY_SELECTED = 1, MENU_ENTRY_NOT_FOUND = -1 };

/** @ghidraAddress USA: 0x8006f1f8 */
s32 GetSelectedMenuEntryIndex(const MenuEntry *entries);

/** @ghidraAddress USA: 0x8006f230 */
void SelectMenuEntryByIndex(MenuEntry *entries, s32 index);

/** @ghidraAddress USA: 0x8006f390 */
void ReleaseMenuEntryCallbacks(MenuEntry *entries, void *context);

#endif
