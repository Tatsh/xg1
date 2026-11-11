#include "n64/cheatlabel.h"
#include "n64/drafts/resultsmodel.h"
#include "n64/drafts/textentryupdate.h"

enum {
    CHEAT_TEXT_UPPERCASE_FIRST = 'A',
    CHEAT_TEXT_UPPERCASE_COUNT = 26,
    CHEAT_TEXT_CASE_DELTA = 'a' - 'A',
    CHEAT_TEXT_DISABLE_SOUND = 41,
    CHEAT_TEXT_ENABLE_SOUND = 34,
    CHEAT_TEXT_SOUND_VOLUME = 0x10000,
    CHEAT_TEXT_SOUND_PAN = 64,
    CHEAT_TEXT_FIRST_FLAG = 1
};

s32 ToggleCheatFromEnteredText(void) {
    const u8 *entered;
    const u8 *name;
    s32 index;
    s32 match;
    s32 left;
    s32 right;

    for (index = 0; g_adCheatCodeNames[index]; index++) {
        entered = g_szTextEntryBuffer;
        name = (const u8 *)g_adCheatCodeNames[index];
        match = 0;
        while (*entered || *name) {
            left = *entered;
            right = *name;
            if ((u32)(left - CHEAT_TEXT_UPPERCASE_FIRST) < CHEAT_TEXT_UPPERCASE_COUNT) {
                left += CHEAT_TEXT_CASE_DELTA;
            }
            if ((u32)(right - CHEAT_TEXT_UPPERCASE_FIRST) < CHEAT_TEXT_UPPERCASE_COUNT) {
                right += CHEAT_TEXT_CASE_DELTA;
            }
            if (left != right) {
                match = -1;
                break;
            }
            entered++;
            name++;
        }
        if (match == 0) {
            if (((s32)g_dwSavedRuntimeFeatureFlags >> index) & CHEAT_TEXT_FIRST_FLAG) {
                QueueSoundEffectWithControls(CHEAT_TEXT_DISABLE_SOUND,
                                             1.0f,
                                             CHEAT_TEXT_SOUND_VOLUME,
                                             CHEAT_TEXT_SOUND_PAN,
                                             0);
                g_dwSavedRuntimeFeatureFlags &= ~(CHEAT_TEXT_FIRST_FLAG << index);
            } else {
                QueueSoundEffectWithControls(CHEAT_TEXT_ENABLE_SOUND,
                                             1.0f,
                                             CHEAT_TEXT_SOUND_VOLUME,
                                             CHEAT_TEXT_SOUND_PAN,
                                             0);
                g_dwSavedRuntimeFeatureFlags |= CHEAT_TEXT_FIRST_FLAG << index;
            }
            return 1;
        }
    }
    return 0;
}
