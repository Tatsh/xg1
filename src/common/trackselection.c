#include "trackselection.h"

#include "resource.h"
#include "sceneanimation.h"

void ReleaseTrackSelectionMenu(void *context) {
    FreeMovableResourceHandle(g_wTrackSelectionItemSpriteHandle);
    FreeMovableResourceHandle(g_wTrackSelectionPanelSpriteHandle);
    FreeMovableResourceHandle(g_wTrackSelectionControlsSpriteHandle);
    FreeMovableResourceHandle(g_wTrackSelectionExtraTrackItemSpriteHandle);
    StopStandaloneSceneAnimationPlayback();
    ReleaseMenuEntryCallbacks(g_adTrackSelectionMenuEntries, context);
    g_nTrackSelectionAdvanceRaceMode = 0;
}
