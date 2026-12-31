#include "n64/frontend/menuentry.h"

void InitializeMenuSelectionCallbacks(MenuEntry *entries, void *context) {
    s32 index;
    s32 selected;

    selected = 0;
    index = 0;
    if (entries[0].callback) {
        do {
            entries[index].callback(entries, index, 0, 0, 0);
            index++;
        } while (entries[index].callback);
        if (entries[0].callback) {
            index = 0;
            do {
                if (!selected) {
                    if (entries[index].flags & MENU_ENTRY_SELECTED) {
                        selected = 1;
                    }
                } else {
                    entries[index].flags &= ~MENU_ENTRY_SELECTED;
                }
                index++;
            } while (entries[index].callback);
        }
    }
    if (!selected && entries[0].callback) {
        index = 0;
        do {
            if (entries[index].flags & MENU_ENTRY_DISABLED) {
                index++;
            } else {
                entries[index].flags |= MENU_ENTRY_SELECTED;
                break;
            }
        } while (entries[index].callback);
    }
}
