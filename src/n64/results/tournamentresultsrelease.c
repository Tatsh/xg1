#include "common/memory.h"
#include "n64/frontend/menubackground.h"
#include "n64/resource/resource.h"
#include "n64/results/raceresults.h"

void ReleaseTournamentResultsScreen(void *context) {
    ReleaseProceduralMenuBackground();
    FreeMovableResourceHandle(g_wResultsResourceHandle);
    RestoreHeapCheckpoint();
}
