#include "n64/pak/pakdispatcher.h"
#include "n64/results/postraceresults.h"
#include "n64/results/raceresults.h"
#include "n64/results/resultsinit.h"

void CompletePostRaceResultsNotification(void) {
    s32 *stage;

    g_nPostRacePendingSaveRequest = 0;
    if (g_adControllerPakOperations[0].dialogResult != 0) {
        g_nPostRaceSessionSavePending = 0;
        g_nPostRaceTournamentSavePending = 0;
        g_nPostRaceProgressSavePending = 0;
    }
    stage = &g_nRaceResultsSavePromptStage;
    (*stage)++;
}
