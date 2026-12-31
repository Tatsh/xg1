#include "n64/audio/sound.h"
#include "n64/frontend/menubackground.h"
#include "n64/results/presentation.h"
#include "n64/results/resultsborder.h"
#include "n64/results/resultscascade.h"
#include "n64/results/resultsupdate.h"
#include "n64/results/tournamentresults.h"

enum { TOURNAMENT_RESULTS_ROW_FLIP_STEP = 12 };

void UpdateTournamentResultsScreen(MenuControllerInput *input, s32 active) {
    if (active) {
        MenuControllerInput *selectedInput = input + g_nFrontendActiveControllerPort;

        if (selectedInput->pressedButtons & (CONT_A | CONT_B | CONT_G | CONT_START)) {
            QueueSoundEffectWithControls(
                RESULTS_ACCEPT_SOUND, 1.0f, RESULTS_MENU_SOUND_VOLUME, RESULTS_SOUND_PAN_CENTER, 0);
            SetMenuTransitionParameters(RESULTS_TRANSITION_OPEN_STYLE,
                                        RESULTS_OUTCOME_OPEN_STEP,
                                        RESULTS_OUTCOME_CLOSE_STYLE,
                                        RESULTS_OUTCOME_CLOSE_STEP,
                                        RESULTS_TRANSITION_WHITE);
            RequestMenuScreenTransition(&g_sResultOutcomePresentationScreen, 0);
        }
    }
    AdvanceProceduralMenuPatterns();
    SkipTournamentBackgroundUpdate();
    UpdateResultsRowFlipCascade(
        input, active, TOURNAMENT_RESULTS_ROW_FLIP_STEP, g_nTournamentHistoryRoundCount + 1);
    g_nPostRaceResultsTick++;
}
