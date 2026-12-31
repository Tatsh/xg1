#include "n64/frontend/textentrycharacter.h"

#ifdef XG1_TEXT_ENTRY_INSERT_INLINE
static __inline__ void InsertTextEntryKey(s32 character)
#else
void InsertTextEntryCharacterAtCursor(u8 character)
#endif
{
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
