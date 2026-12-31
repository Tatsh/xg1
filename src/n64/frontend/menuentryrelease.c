#include "n64/frontend/menuentry.h"

void ReleaseMenuEntryCallbacks(MenuEntry *entries, void *context) {
    s32 index;

    (void)context;
    for (index = 0; entries[index].callback; index++) {
        entries[index].callback(entries, index, MENU_ENTRY_EVENT_RELEASE, 0, 0);
    }
}
