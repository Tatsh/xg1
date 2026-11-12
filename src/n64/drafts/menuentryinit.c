#include "n64/menuentry.h"

void InitializeMenuSelectionCallbacks(MenuEntry *entries, void *context) {
    MenuEntry *callbackEntry;
    MenuEntry *selectionEntry;
    MenuEntry *fallbackEntry;
    s32 index;
    s32 selected;

    selected = 0;
    index = 0;
    if (entries->callback) {
        callbackEntry = entries;
        do {
            callbackEntry->callback(entries, index, 0, 0, 0);
            callbackEntry++;
            index++;
        } while (callbackEntry->callback);
        if (entries->callback) {
            selectionEntry = entries;
            do {
                if (!selected) {
                    if (selectionEntry->flags & MENU_ENTRY_SELECTED) {
                        selected = 1;
                    }
                } else {
                    selectionEntry->flags &= ~MENU_ENTRY_SELECTED;
                }
                if (!(++selectionEntry)->callback) {
                    break;
                }
            } while (1);
        }
    }
    if (!selected && entries->callback) {
        fallbackEntry = entries;
        do {
            if (fallbackEntry->flags & MENU_ENTRY_DISABLED) {
                fallbackEntry++;
            } else {
                fallbackEntry->flags |= MENU_ENTRY_SELECTED;
                break;
            }
        } while (fallbackEntry->callback);
    }
}
