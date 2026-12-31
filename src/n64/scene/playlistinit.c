#include "n64/scene/playlistinit.h"

#include "common/memory.h"
#include "n64/audio/spatialsound.h"
#include "n64/frontend/menufade.h"
#include "n64/graphics/raceviewport.h"
#include "n64/resource/resource.h"
#include "n64/scene/lensflare.h"
#include "n64/scene/orderedanimation.h"
#include "n64/scene/playlistupdate.h"
#include "n64/scene/scheduledanimationload.h"
#include "n64/transition/framebuffertransition.h"

enum {
    PLAYLIST_INIT_ENTRY_SPRITE_RESOURCE = 24,
    PLAYLIST_INIT_OVERLAY_SPRITE_RESOURCE = 45,
    PLAYLIST_INIT_OVERLAY_ANIMATION_RESOURCE = 49,
    PLAYLIST_INIT_PRESENTATION_SELECTION = 1,
    PLAYLIST_INIT_VIEWPORT_COUNT = 1,
    PLAYLIST_INIT_VIEWPORT_WIDTH = 320,
    PLAYLIST_INIT_VIEWPORT_HEIGHT = 240,
    PLAYLIST_INIT_SOUND_SAMPLE = 0
};

void InitializeScenePlaylistPresentation(void) {
    s32 index;
    ScenePlaylistAnimationEntry *entry;
    SceneAnimationData *data;
    f32 pitch;

    SaveHeapCheckpoint();
    g_wScenePlaylistEntrySpriteHandle =
        LoadResourceWithMovableHandle(PLAYLIST_INIT_ENTRY_SPRITE_RESOURCE);
    g_wScenePlaylistOverlaySpriteHandle =
        LoadResourceWithMovableHandle(PLAYLIST_INIT_OVERLAY_SPRITE_RESOURCE);
    LoadScenePresentationResources(PLAYLIST_INIT_PRESENTATION_SELECTION);
    ResetLensFlareSourceRegistry();
    g_nActiveRaceViewportCount = PLAYLIST_INIT_VIEWPORT_COUNT;
    g_adRaceViewportRectangles[0].left = 0;
    g_adRaceViewportRectangles[0].top = 0;
    g_adRaceViewportRectangles[0].width = PLAYLIST_INIT_VIEWPORT_WIDTH;
    g_adRaceViewportRectangles[0].height = PLAYLIST_INIT_VIEWPORT_HEIGHT;
    g_adRaceViewportRectangles[0].projectionScale[0] = g_flScenePlaylistProjectionX;
    g_adRaceViewportRectangles[0].projectionScale[1] = g_flScenePlaylistProjectionY;
    g_adRaceViewportRectangles[0].projectionOffset[0] = g_flScenePlaylistProjectionX;
    g_adRaceViewportRectangles[0].projectionOffset[1] = g_flScenePlaylistProjectionY;
    for (index = 0;
         index < sizeof(g_adScenePlaylistAnimations) / sizeof(g_adScenePlaylistAnimations[0]);
         index++) {
        entry = &g_adScenePlaylistAnimations[index];
        entry->stateHandle = AllocateMovableResourceHandle(sizeof(SceneAnimationRenderState));
        entry->state = GetResourceHandlePointer(entry->stateHandle);
        entry->dataHandle = LoadResourceWithMovableHandle(entry->resourceId);
        ResetSceneAnimationState(entry->state);
        data = GetResourceHandlePointer(entry->dataHandle);
        InitializeSceneAnimationState(data, entry->state);
    }
    g_wScenePlaylistOverlayAnimationStateHandle =
        AllocateMovableResourceHandle(sizeof(SceneAnimationRenderState));
    g_pScenePlaylistOverlayAnimationState =
        GetResourceHandlePointer(g_wScenePlaylistOverlayAnimationStateHandle);
    g_wScenePlaylistOverlayAnimationDataHandle =
        LoadResourceWithMovableHandle(PLAYLIST_INIT_OVERLAY_ANIMATION_RESOURCE);
    ResetSceneAnimationState(g_pScenePlaylistOverlayAnimationState);
    data = GetResourceHandlePointer(g_wScenePlaylistOverlayAnimationDataHandle);
    pitch = g_flScenePlaylistInitialPitch;
    InitializeSceneAnimationState(data, g_pScenePlaylistOverlayAnimationState);
    g_nScenePlaylistSequenceIndex = 0;
    g_nScenePlaylistCurrentEntry = g_adScenePlaylistSequence[0].animationIndex;
    g_nScenePlaylistCurrentOverlayEnabled = 0;
    g_nScenePlaylistOutgoingEntry = PLAYLIST_TRANSITION_NONE;
    g_nScenePlaylistTransitionProgressFixed16 = PLAYLIST_UPDATE_FIXED_ONE;
    g_nScenePlaylistTransitionStepFixed16 = PLAYLIST_UPDATE_FIXED_ONE;
    g_nScenePlaylistOutgoingTransitionPattern = PLAYLIST_TRANSITION_NONE;
    g_nScenePlaylistOutgoingOverlayEnabled = 0;
    g_nClearFramebufferBeforeMenuDraw = 0;
    g_pSceneAnimationBackgroundRenderer = RenderScreenTransitionPattern;
    g_nScenePlaylistUpdateCount = 0;
    g_nScenePlaylistTextClockFixed16 = PLAYLIST_TRANSITION_NONE;
    g_wScenePlaylistSoundChannelsHandle = AllocateMovableResourceHandle(
        sizeof(ScenePlaylistSoundChannel) * SCENE_PLAYLIST_SOUND_CHANNEL_COUNT);
    g_pScenePlaylistSoundChannels = GetResourceHandlePointer(g_wScenePlaylistSoundChannelsHandle);
    for (index = 0; index < SCENE_PLAYLIST_SOUND_CHANNEL_COUNT; index++) {
        g_pScenePlaylistSoundChannels[index].basePitchMultiplier = pitch;
        g_pScenePlaylistSoundChannels[index].baseVolumeFixed16 = 0;
        g_pScenePlaylistSoundChannels[index].dopplerMultiplier = pitch;
        g_pScenePlaylistSoundChannels[index].pitchMultiplier = pitch;
        g_pScenePlaylistSoundChannels[index].volumeFixed16 = 0;
        g_pScenePlaylistSoundChannels[index].pan = 0;
        g_pScenePlaylistSoundChannels[index].soundId =
            QueueCallbackSoundEffect(PLAYLIST_INIT_SOUND_SAMPLE,
                                     HandleScenePlaylistSoundChannel,
                                     (u32)&g_pScenePlaylistSoundChannels[index],
                                     0);
    }
    g_nScenePlaylistCurrentSoundChannelOffset = 0;
    g_nScenePlaylistOutgoingSoundChannelOffset = SCENE_PLAYLIST_SPATIAL_CHANNEL_COUNT;
}
