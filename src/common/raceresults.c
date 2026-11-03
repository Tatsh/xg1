#include "raceresults.h"

#include "memory.h"
#include "menubackground.h"
#include "resource.h"

void ReleaseTournamentResultsScreen(void *context) {
    ReleaseProceduralMenuBackground();
    FreeMovableResourceHandle(g_wResultsResourceHandle);
    RestoreHeapCheckpoint();
}

void AdvanceRaceResultsSavePromptStage(void) {
    g_nRaceResultsSavePromptStage++;
}
