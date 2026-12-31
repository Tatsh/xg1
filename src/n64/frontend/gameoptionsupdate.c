#include "common/sceneanimation.h"
#include "n64/audio/sound.h"
#include "n64/frontend/gameoptions.h"
#include "n64/frontend/modeselection.h"
#include "n64/frontend/textentry.h"
#include "n64/libultra/include/io.h"
#include "n64/results/postraceresults.h"
#include "n64/tournament/tournamentroster.h"

enum { GAME_OPTIONS_PASSWORD_ENTRY = 5 };

void UpdateGameOptionsMenu(MenuControllerInput *input, s32 active) {
    s32 selected;
    MenuControllerInput *selectedInput;

    selected = UpdateMenuEntryInput(g_adGameOptionsMenuEntries, input, active);
    if (active) {
        if (selected == 0 ||
            ((selectedInput = input + g_nFrontendActiveControllerPort)->pressedButtons &
             (CONT_START | CONT_B | CONT_G))) {
            QueueSoundEffectWithControls(SOUND_EFFECT_MENU_ACCEPT,
                                         1.0f,
                                         MODE_SELECTION_SOUND_VOLUME,
                                         MODE_SELECTION_SOUND_PAN_CENTER,
                                         0);
            SetMenuTransitionParameters(MODE_SELECTION_OPEN_STYLE,
                                        MODE_SELECTION_OPEN_STEP,
                                        MODE_SELECTION_CANCEL_CLOSE_STYLE,
                                        MODE_SELECTION_CLOSE_STEP,
                                        MODE_SELECTION_TRANSITION_WHITE);
            RequestMenuScreenTransition(&g_sRaceModeSelectionScreen, 0);
        } else if (selected == GAME_OPTIONS_PASSWORD_ENTRY) {
            g_szProgressPasswordEntryBuffer[0] = 0;
            OpenTextEntryDialog(MODE_SELECTION_PASSWORD_PROMPT,
                                MODE_SELECTION_PASSWORD_LENGTH,
                                (u8 *)g_szProgressPasswordEntryBuffer,
                                (void *)(long)selected,
                                HandleProgressPasswordEntryResult,
                                0,
                                0);
        }
    }
    UpdateStandaloneSceneAnimationPlayback();
}
