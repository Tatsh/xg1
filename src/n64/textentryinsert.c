#include "n64/drafts/textentrycharacter.h"

void InsertTextEntryCharacterAtCursor(u8 character) {
    s32 index;

    if ((u32)g_nTextEntryLength < g_dwTextEntryMaximumLength) {
        for (index = g_nTextEntryLength; index >= TEXT_ENTRY_CURSOR; index--) {
            g_szTextEntryBuffer[index + 1] = g_szTextEntryBuffer[index];
        }
        g_szTextEntryBuffer[TEXT_ENTRY_CURSOR] = character;
        g_nTextEntryLength++;
        TEXT_ENTRY_CURSOR++;
    }
}
