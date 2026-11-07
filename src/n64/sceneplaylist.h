#ifndef XG1_SCENEPLAYLIST_H
#define XG1_SCENEPLAYLIST_H

#include "sceneanimation.h"

enum { SCENE_PLAYLIST_ANIMATION_COUNT = 7 };

typedef struct {
    u32 resourceId;
    u16 stateHandle;
    u16 dataHandle;
    SceneAnimationState *state;
} ScenePlaylistAnimationEntry;

/** @ghidraAddress USA: 0x8010b6cc */
extern ScenePlaylistAnimationEntry g_adScenePlaylistAnimations[SCENE_PLAYLIST_ANIMATION_COUNT];

/** @ghidraAddress USA: 0x8017a91c */
extern SceneAnimationState *g_pScenePlaylistOverlayAnimationState;

/** @ghidraAddress USA: 0x8017a918 */
extern u16 g_wScenePlaylistOverlayAnimationStateHandle;

/** @ghidraAddress USA: 0x8017a91a */
extern u16 g_wScenePlaylistOverlayAnimationDataHandle;

/** @ghidraAddress USA: 0x8017a920 */
extern u16 g_wScenePlaylistEntrySpriteHandle;

/** @ghidraAddress USA: 0x8017a922 */
extern u16 g_wScenePlaylistOverlaySpriteHandle;

/** @ghidraAddress USA: 0x8017a924 */
extern u16 g_wScenePlaylistSoundChannelsHandle;

/** @ghidraAddress USA: 0x8010b800 */
extern u32 g_dwFrontendSessionInitializationMarker;

/** @ghidraAddress USA: 0x800d7a68 */
void ReleaseScenePlaylistPresentation(void);

typedef struct {
    s32 soundId;
    f32 basePitchMultiplier;
    f32 baseVolumeFixed16;
    f32 dopplerMultiplier;
    f32 pitchMultiplier;
    f32 volumeFixed16;
    s32 pan;
} ScenePlaylistSoundChannel;

enum { SCENE_PLAYLIST_SOUND_CHANNEL_COUNT = 8, SCENE_PLAYLIST_SOUND_INACTIVE = -1 };

/** @ghidraAddress USA: 0x8017a928 */
extern ScenePlaylistSoundChannel *g_pScenePlaylistSoundChannels;

/** @ghidraAddress USA: 0x800da6bc */
void StopScenePlaylistSounds(void);

#endif
