#include "n64/bracketscreen.h"
#include "n64/drafts/modeselection.h"
#include "n64/drafts/tournamentroster.h"
#include "n64/menubackground.h"
#include "n64/presentation.h"
#include "n64/sound.h"
#include "n64/tournamentbracket.h"
#include "n64/trackselectionupdate.h"

void UpdateTournamentBracketScreenInput(MenuControllerInput *input, s32 active) {
    if (active) {
        MenuControllerInput *selectedInput = input + g_nFrontendActiveControllerPort;
        u32 buttons = selectedInput->pressedButtons;

        if (buttons & (CONT_A | CONT_START)) {
            QueueSoundEffectWithControls(SOUND_EFFECT_MENU_ACCEPT,
                                         1.0f,
                                         MODE_SELECTION_SOUND_VOLUME,
                                         MODE_SELECTION_SOUND_PAN_CENTER,
                                         0);
            RequestMenuScreenTransition(&g_sVehicleSelectionScreen, 0);
        } else if (buttons & (CONT_B | CONT_G)) {
            if (g_pTournamentBracketReturnScreen == &g_sTournamentRosterScreen ||
                g_pTournamentBracketReturnScreen == &g_sRaceModeSelectionScreen) {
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
                RequestMenuScreenTransition(g_pTournamentBracketReturnScreen, 0);
            }
        }
    }
    AdvanceProceduralMenuPatterns();
    SkipTournamentBackgroundUpdate();
}
