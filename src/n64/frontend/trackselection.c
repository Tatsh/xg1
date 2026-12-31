#include "n64/frontend/trackselection.h"

#include "common/sceneanimation.h"
#include "n64/resource/resource.h"

void ReleaseTrackSelectionMenu(void *context) {
    FreeMovableResourceHandle(g_wTrackSelectionItemSpriteHandle);
    FreeMovableResourceHandle(g_wTrackSelectionPanelSpriteHandle);
    FreeMovableResourceHandle(g_wTrackSelectionControlsSpriteHandle);
    FreeMovableResourceHandle(g_wTrackSelectionExtraTrackItemSpriteHandle);
    StopStandaloneSceneAnimationPlayback();
    ReleaseMenuEntryCallbacks(g_adTrackSelectionMenuEntries, context);
    g_nTrackSelectionAdvanceRaceMode = 0;
}
