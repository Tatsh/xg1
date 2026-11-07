#include "gameoptions.h"

#include "common/memory.h"
#include "resource.h"
#include "sceneanimation.h"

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
