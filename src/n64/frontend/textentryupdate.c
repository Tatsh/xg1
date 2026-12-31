#include "n64/frontend/textentryupdate.h"

static __inline__ MenuControllerInput *SelectedTextEntryInput(MenuControllerInput *input) {
    return input + g_nFrontendActiveControllerPort;
}

static __inline__ u16 CycleTextEntryCharacterVariant(u16 value, u32 forward) {
    const u16 *group;
    const u16 *character;

    for (group = g_awTextEntryCharacterVariants; *group; group = character + 1) {
        for (character = group; *character; character++) {
            if (*character == value) {
                if (forward) {
                    character++;
                    if (!*character) {
                        character = group;
                    }
                } else {
                    character--;
                    if (character < group) {
                        do {
                            character++;
                        } while (character[1]);
                    }
                }
                return *character;
            }
        }
    }
    return value;
}

void UpdateTextEntryDialog(MenuControllerInput *input, s32 active) {
    s32 update = 0;
    s32 i;
    u32 forward;
    MenuControllerInput *selectedInput;
    MenuControllerInput *consumedInput;
    MenuControllerInput *directionInput;

    switch (g_nTextEntryDialogState) {
    case TEXT_ENTRY_OPENING:
        g_dTextEntryOpenAmount = g_nTextEntryFullScreenLayout ?
                                     g_dTextEntryOpenAmount + TEXT_ENTRY_OPEN_FULL_SCREEN_STEP :
                                     g_dTextEntryOpenAmount + TEXT_ENTRY_OPEN_WINDOW_STEP;
        if (g_dTextEntryOpenAmount >= TEXT_ENTRY_OPEN_AMOUNT) {
            g_dTextEntryOpenAmount = TEXT_ENTRY_OPEN_AMOUNT;
            g_nTextEntryDialogState = TEXT_ENTRY_EDITING;
        }
        break;
    case TEXT_ENTRY_EDITING:
        if (!active) {
            break;
        }
        if (SelectedTextEntryInput(input)->pressedButtons & CONT_START) {
            if (!g_nTextEntryFullScreenLayout && ToggleCheatFromEnteredText()) {
                g_nTextEntryDialogState = TEXT_ENTRY_CLOSING;
                if (g_pTextEntryCompletionCallback) {
                    g_pTextEntryCompletionCallback(0, g_pTextEntryCompletionContext);
                }
            } else {
                QueueSoundEffectWithControls(SOUND_EFFECT_MENU_ACCEPT,
                                             1.0f,
                                             TEXT_ENTRY_SOUND_VOLUME,
                                             TEXT_ENTRY_SOUND_PAN_CENTER,
                                             0);
                if (g_pTextEntryDestination) {
                    for (i = 0; g_szTextEntryBuffer[i]; i++) {
                        g_pTextEntryDestination[i] = g_szTextEntryBuffer[i];
                    }
                    g_pTextEntryDestination[i] = 0;
                }
                g_nTextEntryDialogState = TEXT_ENTRY_CLOSING;
                if (g_pTextEntryCompletionCallback) {
                    g_pTextEntryCompletionCallback(1, g_pTextEntryCompletionContext);
                }
            }
        }
        if (SelectedTextEntryInput(input)->pressedButtons & CONT_G) {
            QueueSoundEffectWithControls(SOUND_EFFECT_MENU_ACCEPT,
                                         1.0f,
                                         TEXT_ENTRY_SOUND_VOLUME,
                                         TEXT_ENTRY_SOUND_PAN_CENTER,
                                         0);
            g_nTextEntryDialogState = TEXT_ENTRY_CLOSING;
            if (g_pTextEntryCompletionCallback) {
                g_pTextEntryCompletionCallback(0, g_pTextEntryCompletionContext);
            }
        }
        if (SelectedTextEntryInput(input)->repeatedButtons & CONT_L) {
            QueueSoundEffectWithControls(SOUND_EFFECT_MENU_ACCEPT,
                                         1.0f,
                                         TEXT_ENTRY_SOUND_VOLUME,
                                         TEXT_ENTRY_SOUND_PAN_CENTER,
                                         0);
            if (--g_nTextEntryCharacterPage < 0) {
                g_nTextEntryCharacterPage = TEXT_ENTRY_CHARACTER_PAGES - 1;
            }
            RefreshTextEntryCharacterKeys();
        }
        if (SelectedTextEntryInput(input)->repeatedButtons & CONT_R) {
            QueueSoundEffectWithControls(SOUND_EFFECT_MENU_ACCEPT,
                                         1.0f,
                                         TEXT_ENTRY_SOUND_VOLUME,
                                         TEXT_ENTRY_SOUND_PAN_CENTER,
                                         0);
            if (++g_nTextEntryCharacterPage >= TEXT_ENTRY_CHARACTER_PAGES) {
                g_nTextEntryCharacterPage = 0;
            }
            RefreshTextEntryCharacterKeys();
        }
        if ((SelectedTextEntryInput(input)->repeatedButtons & CONT_B) && TEXT_ENTRY_CURSOR) {
            QueueSoundEffectWithControls(SOUND_EFFECT_MENU_ACCEPT,
                                         1.0f,
                                         TEXT_ENTRY_SOUND_VOLUME,
                                         TEXT_ENTRY_SOUND_PAN_CENTER,
                                         0);
            for (i = TEXT_ENTRY_CURSOR - 1; i < g_nTextEntryLength; i++) {
                g_szTextEntryBuffer[i] = g_szTextEntryBuffer[i + 1];
            }
            g_nTextEntryLength--;
            TEXT_ENTRY_CURSOR--;
        }
        if (((selectedInput = input + g_nFrontendActiveControllerPort)->repeatedButtons & CONT_E) ||
            (selectedInput->repeatedButtons & CONT_D)) {
            i = TEXT_ENTRY_CURSOR;
            i -= i >= g_nTextEntryLength;
            if (i >= 0) {
                QueueSoundEffectWithControls(SOUND_EFFECT_MENU_ACCEPT,
                                             1.0f,
                                             TEXT_ENTRY_SOUND_VOLUME,
                                             TEXT_ENTRY_SOUND_PAN_CENTER,
                                             0);
                forward =
                    (directionInput = input + g_nFrontendActiveControllerPort)->repeatedButtons &
                    CONT_E;
                g_szTextEntryBuffer[i] =
                    CycleTextEntryCharacterVariant(g_szTextEntryBuffer[i], forward);
            }
        }
        if ((SelectedTextEntryInput(input)->repeatedButtons & CONT_C) && TEXT_ENTRY_CURSOR) {
            QueueSoundEffectWithControls(SOUND_EFFECT_MENU_NAVIGATE,
                                         1.0f,
                                         TEXT_ENTRY_SOUND_VOLUME,
                                         TEXT_ENTRY_SOUND_PAN_CENTER,
                                         0);
            TEXT_ENTRY_CURSOR--;
        }
        if ((SelectedTextEntryInput(input)->repeatedButtons & CONT_F) &&
            (u32)TEXT_ENTRY_CURSOR < (u32)g_nTextEntryLength) {
            QueueSoundEffectWithControls(SOUND_EFFECT_MENU_NAVIGATE,
                                         1.0f,
                                         TEXT_ENTRY_SOUND_VOLUME,
                                         TEXT_ENTRY_SOUND_PAN_CENTER,
                                         0);
            TEXT_ENTRY_CURSOR++;
        }
        consumedInput = SelectedTextEntryInput(input);
        consumedInput->pressedButtons &= ~TEXT_ENTRY_CONSUMED_BUTTONS;
        consumedInput->repeatedButtons &= ~TEXT_ENTRY_CONSUMED_BUTTONS;
        update = 1;
        break;
    case TEXT_ENTRY_CLOSING:
        g_dTextEntryOpenAmount -= TEXT_ENTRY_CLOSE_STEP;
        if (g_dTextEntryOpenAmount <= 0) {
            RequestMenuScreenClose(GetCurrentMenuScreen());
        }
        break;
    }
    g_nTextEntryOpacity =
        (u32)TEXT_ENTRY_MAX(0,
                            TEXT_ENTRY_MIN(g_dTextEntryOpenAmount * TEXT_ENTRY_OPACITY_SCALE,
                                           TEXT_ENTRY_OPACITY_SCALE));
    UpdateMenuEntryInput(g_adTextEntryKeyboardEntries, input, update);
}
