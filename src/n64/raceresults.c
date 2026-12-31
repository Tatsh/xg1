#include "raceresults.h"

#include "common/memory.h"
#include "resource.h"
#include "sceneanimation.h"

void ReleasePostRaceResultsScreen(void *context) {
    ReleaseMenuEntryCallbacks(g_adPostRaceResultsMenuEntries, context);
    FreeMovableResourceHandle(g_wPostRaceResultsRowsHandle);
    FreeMovableResourceHandle(g_wPostRaceResultsSpriteHandle);
    FreeMovableResourceHandle(g_wResultsResourceHandle);
    StopStandaloneSceneAnimationPlayback();
    RestoreHeapCheckpoint();
}
