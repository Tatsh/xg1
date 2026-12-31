#include "n64/frontend/racemodeselection.h"

#include "common/memory.h"
#include "common/sceneanimation.h"
#include "n64/resource/resource.h"

void ReleaseRaceModeSelectionMenu(void *context) {
    StopStandaloneSceneAnimationPlayback();
    FreeMovableResourceHandle(g_wRaceModeSelectionItemSpriteHandle);
    FreeMovableResourceHandle(g_wRaceModeSelectionPanelSpriteHandle);
    FreeMovableResourceHandle(g_wRaceModeSelectionDecorationSpriteHandle);
    ReleaseMenuEntryCallbacks(g_adRaceModeSelectionMenuEntries, context);
    RestoreHeapCheckpoint();
}
