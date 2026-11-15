#include "n64/drafts/pakdispatcher.h"
#include "n64/drafts/postraceresults.h"
#include "n64/drafts/resultsinit.h"
#include "n64/raceresults.h"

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
