#include "n64/frontend/gameoptions.h"

#include "common/memory.h"
#include "common/sceneanimation.h"
#include "n64/resource/resource.h"

void ReleaseGameOptionsMenu(void *context) {
    ReleaseMenuEntryCallbacks(g_adGameOptionsMenuEntries, context);
    FreeMovableResourceHandle(g_wGameOptionsLanguageTextureHandle);
    FreeMovableResourceHandle(g_wGameOptionsSliderSpriteHandle);
    g_nBikeLabelDisplayMode =
        g_adGameOptionsMenuEntries[GAME_OPTIONS_BIKE_LABELS].transition.pendingChoice;
    g_nWeaponsEnabled =
        g_adGameOptionsMenuEntries[GAME_OPTIONS_WEAPONS].transition.pendingChoice != 0;
    StopStandaloneSceneAnimationPlayback();
    RestoreHeapCheckpoint();
}
