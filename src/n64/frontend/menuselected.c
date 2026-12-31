#include "n64/frontend/menuentry.h"

#ifndef XG1_MENU_SELECTED_DEFINITION
#define XG1_MENU_SELECTED_DEFINITION
#endif

XG1_MENU_SELECTED_DEFINITION s32 GetSelectedMenuEntryIndex(const MenuEntry *entries) {
    s32 index = 0;
    s32 result;

    while (entries->callback) {
        if (entries->flags & MENU_ENTRY_SELECTED) {
            result = index;
            goto done;
        }
        entries++;
        index++;
    }
    result = MENU_ENTRY_NOT_FOUND;
done:
    return result;
}
