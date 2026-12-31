#include "n64/frontend/menuentry.h"

void SelectMenuEntryByIndex(MenuEntry *entries, s32 index) {
    s32 i;

    for (i = 0; entries[i].callback; i++) {
        entries[i].flags &= ~MENU_ENTRY_SELECTED;
    }
    if (index >= 0) {
        entries[index].flags |= MENU_ENTRY_SELECTED;
    }
}
