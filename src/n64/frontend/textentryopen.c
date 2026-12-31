#include "n64/frontend/menufade.h"
#include "n64/frontend/textentry.h"
#include "n64/frontend/textentrycharacter.h"
#include "n64/frontend/textentryrender.h"
#include "n64/frontend/textentryupdate.h"
#include "n64/results/resultsinit.h"

void OpenTextEntryDialog(u32 promptTextId,
                         u32 maximumLength,
                         u8 *destination,
                         void *context,
                         TextEntryCompletionCallback callback,
                         s32 fullScreen,
                         const u16 *promptArgument) {
    u8 *source;
    u8 *target;
    u8 *scan;
    s32 length;

    if (destination != 0) {
        length = 0;
        if (destination[0] != 0) {
            source = destination;
            target = g_szTextEntryBuffer;
            do {
                *target = *source++;
                length++;
                target++;
            } while (*source != 0);
        }
        g_szTextEntryBuffer[length] = 0;
    } else {
        g_szTextEntryBuffer[0] = 0;
    }

    length = 0;
    scan = g_szTextEntryBuffer;
    while (*scan != 0) {
        scan++;
        length++;
    }
    g_adTextEntryKeyboardEntries[TEXT_ENTRY_FIELD_INDEX].value.textBuffer = g_szTextEntryBuffer;
    g_pTextEntryCompletionCallback = callback;
    g_pTextEntryCompletionContext = context;
    g_pTextEntryDestination = destination;
    TEXT_ENTRY_CURSOR = length;
    g_nTextEntryLength = length;
    g_nTextEntryDialogState = TEXT_ENTRY_OPENING;
    g_dwTextEntryPromptTextId = promptTextId;
    if (maximumLength >= TEXT_ENTRY_BUFFER_CAPACITY) {
        maximumLength = TEXT_ENTRY_BUFFER_CAPACITY - 1;
    }
    g_dwTextEntryMaximumLength = maximumLength;
    g_dTextEntryOpenAmount = 0;
    g_nTextEntryOpacity = 0;
    g_nTextEntryFullScreenLayout = fullScreen;
    g_pTextEntryPromptArgument = promptArgument;
    InsertMenuScreen((MenuScreenDescriptor *)g_adTextEntryScreenDescriptor,
                     MENU_FADE_AFTER_CURRENT,
                     MENU_FADE_FOCUS);
}
