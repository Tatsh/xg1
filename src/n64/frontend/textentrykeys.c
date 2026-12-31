#include "n64/frontend/textentry.h"

enum { TEXT_ENTRY_PROGRESS_PASSWORD_PROMPT = 140 };

void RefreshTextEntryCharacterKeys(void) {
    MenuEntry *entry;
    u32 index;
    u8 character;

    for (index = 0; index < TEXT_ENTRY_CHARACTER_KEYS_PER_PAGE; index++) {
        entry = &g_adTextEntryKeyboardEntries[index];
        character = g_abTextEntryCharacterPages[g_nTextEntryCharacterPage][index];
        if (character != 0 &&
            (g_dwTextEntryPromptTextId != TEXT_ENTRY_PROGRESS_PASSWORD_PROMPT ||
             (character != 'A' && (character != 'a' & character != 'E') &&
              (character != 'e' & character != 'I') && (character != 'i' & character != 'O') &&
              (character != 'o' & character != 'U') && character != 'u'))) {
            entry->value.index = character;
            entry->flags &= ~MENU_ENTRY_DISABLED;
        } else {
            entry->value.index = 0;
            entry->flags |= MENU_ENTRY_DISABLED;
        }
    }
}
