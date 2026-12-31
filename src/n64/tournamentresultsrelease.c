#include "common/memory.h"
#include "menubackground.h"
#include "raceresults.h"
#include "resource.h"

void ReleaseTournamentResultsScreen(void *context) {
    ReleaseProceduralMenuBackground();
    FreeMovableResourceHandle(g_wResultsResourceHandle);
    RestoreHeapCheckpoint();
}
