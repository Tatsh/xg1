#include "menuentry.h"

s32 GetSelectedMenuEntryIndex(const MenuEntry *entries) {
    s32 index = 0;

    while (entries->callback) {
        if (entries->flags & MENU_ENTRY_SELECTED) {
            return index;
        }
        entries++;
        index++;
    }
    return MENU_ENTRY_NOT_FOUND;
}

void SelectMenuEntryByIndex(MenuEntry *entries, s32 index) {
    s32 i;

    for (i = 0; entries[i].callback; i++) {
        entries[i].flags &= ~MENU_ENTRY_SELECTED;
    }
    if (index >= 0) {
        entries[index].flags |= MENU_ENTRY_SELECTED;
    }
}
