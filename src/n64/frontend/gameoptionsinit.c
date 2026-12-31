#include "common/memory.h"
#include "common/sceneanimation.h"
#include "n64/frontend/gameoptions.h"
#include "n64/resource/resource.h"

void InitializeGameOptionsMenu(void *context) {
    s32 bikeLabels;
    s32 weapons;

    SaveHeapCheckpoint();
    g_wGameOptionsLanguageTextureHandle =
        LoadResourceWithMovableHandle(GAME_OPTIONS_LANGUAGE_TEXTURE_RESOURCE);
    g_wGameOptionsSliderSpriteHandle =
        LoadResourceWithMovableHandle(GAME_OPTIONS_SLIDER_SPRITE_RESOURCE);
    bikeLabels = g_wBikeLabelDisplayModeChoice;
    weapons = g_nWeaponsEnabled != 0;
    g_adGameOptionsMenuEntries[GAME_OPTIONS_BIKE_LABELS].transition.pendingChoice = bikeLabels;
    g_adGameOptionsMenuEntries[GAME_OPTIONS_BIKE_LABELS].value.index = bikeLabels;
    g_adGameOptionsMenuEntries[GAME_OPTIONS_WEAPONS].transition.pendingChoice = weapons;
    g_adGameOptionsMenuEntries[GAME_OPTIONS_WEAPONS].value.index = weapons;
    InitializeMenuSelectionCallbacks(g_adGameOptionsMenuEntries, context);
    LoadMenuSceneAnimation(GAME_OPTIONS_SCENE_ANIMATION);
}
