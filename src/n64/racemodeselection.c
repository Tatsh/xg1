#include "racemodeselection.h"

#include "common/memory.h"
#include "resource.h"
#include "sceneanimation.h"

void ReleaseRaceModeSelectionMenu(void *context) {
    StopStandaloneSceneAnimationPlayback();
    FreeMovableResourceHandle(g_wRaceModeSelectionItemSpriteHandle);
    FreeMovableResourceHandle(g_wRaceModeSelectionPanelSpriteHandle);
    FreeMovableResourceHandle(g_wRaceModeSelectionDecorationSpriteHandle);
    ReleaseMenuEntryCallbacks(g_adRaceModeSelectionMenuEntries, context);
    RestoreHeapCheckpoint();
}
