#include "n64/results/raceresults.h"

#include "common/memory.h"
#include "common/sceneanimation.h"
#include "n64/resource/resource.h"

void ReleasePostRaceResultsScreen(void *context) {
    ReleaseMenuEntryCallbacks(g_adPostRaceResultsMenuEntries, context);
    FreeMovableResourceHandle(g_wPostRaceResultsRowsHandle);
    FreeMovableResourceHandle(g_wPostRaceResultsSpriteHandle);
    FreeMovableResourceHandle(g_wResultsResourceHandle);
    StopStandaloneSceneAnimationPlayback();
    RestoreHeapCheckpoint();
}
