#include "common/memory.h"
#include "n64/resource/resource.h"
#include "n64/scene/sceneplaylist.h"

void ReleaseScenePlaylistPresentation(void) {
    u32 index;

    for (index = 0; index < SCENE_PLAYLIST_ANIMATION_COUNT; index++) {
        ReleaseSceneAnimationSlotKinds(g_adScenePlaylistAnimations[index].state);
        FreeMovableResourceHandle(g_adScenePlaylistAnimations[index].stateHandle);
        FreeMovableResourceHandle(g_adScenePlaylistAnimations[index].dataHandle);
    }
    ReleaseSceneAnimationSlotKinds(g_pScenePlaylistOverlayAnimationState);
    FreeMovableResourceHandle(g_wScenePlaylistOverlayAnimationStateHandle);
    FreeMovableResourceHandle(g_wScenePlaylistOverlayAnimationDataHandle);
    FreeMovableResourceHandle(g_wScenePlaylistEntrySpriteHandle);
    FreeMovableResourceHandle(g_wScenePlaylistOverlaySpriteHandle);
    StopScenePlaylistSounds();
    FreeMovableResourceHandle(g_wScenePlaylistSoundChannelsHandle);
    RestoreHeapCheckpoint();
    g_pSceneAnimationBackgroundRenderer = 0;
    g_dwFrontendSessionInitializationMarker = 0;
}
