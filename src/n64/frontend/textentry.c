#include "n64/frontend/textentry.h"

#include "n64/frontend/menu.h"

void InitializeTextEntryKeyboard(void *context) {
    MenuEntry *entry;

    if (g_nTextEntryFullScreenLayout) {
        for (entry = g_adTextEntryKeyboardEntries; entry->callback; ++entry) {
            entry->y = (s32)((u32)entry->y + (entry[1].callback ?
                                                  TEXT_ENTRY_FULL_SCREEN_KEY_Y_OFFSET :
                                                  TEXT_ENTRY_FULL_SCREEN_CONTROL_Y_OFFSET));
        }
    }
    RefreshTextEntryCharacterKeys();
    InitializeMenuSelectionCallbacks(g_adTextEntryKeyboardEntries, context);
    g_bTextEntryControllerPort = g_nFrontendControllerPortOverride;
}

void ReleaseTextEntryKeyboard(void *context) {
    MenuEntry *entry;

    ReleaseMenuEntryCallbacks(g_adTextEntryKeyboardEntries, context);
    if (g_nTextEntryFullScreenLayout) {
        for (entry = g_adTextEntryKeyboardEntries; entry->callback; ++entry) {
            entry->y = (s32)((u32)entry->y - (entry[1].callback ?
                                                  TEXT_ENTRY_FULL_SCREEN_KEY_Y_OFFSET :
                                                  TEXT_ENTRY_FULL_SCREEN_CONTROL_Y_OFFSET));
        }
    }
}
