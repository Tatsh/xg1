#include "n64/menuentry.h"

#ifndef XG1_MENU_SELECTED_DEFINITION
#define XG1_MENU_SELECTED_DEFINITION
#endif

XG1_MENU_SELECTED_DEFINITION s32 GetSelectedMenuEntryIndex(const MenuEntry *entries) {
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
