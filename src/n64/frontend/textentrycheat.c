#include "n64/frontend/cheatlabel.h"
#include "n64/frontend/textentryupdate.h"
#include "n64/results/resultsmodel.h"

#define XG1_STRING_COMPARE_DEFINITION extern __inline__
#include "common/stringcompare.c"
#undef XG1_STRING_COMPARE_DEFINITION

enum {
    CHEAT_TEXT_DISABLE_SOUND = 41,
    CHEAT_TEXT_ENABLE_SOUND = 34,
    CHEAT_TEXT_SOUND_VOLUME = 0x10000,
    CHEAT_TEXT_SOUND_PAN = 64,
    CHEAT_TEXT_FIRST_FLAG = 1
};

s32 ToggleCheatFromEnteredText(void) {
    s32 index;
    s32 match;

    for (index = 0; g_adCheatCodeNames[index]; index++) {
        match = CompareAsciiStringsIgnoringCase(g_szTextEntryBuffer,
                                                (const u8 *)g_adCheatCodeNames[index]);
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
