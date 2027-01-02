#ifndef XG1_SCENEPLAYLIST_H
#define XG1_SCENEPLAYLIST_H

/**
 * @file
 * Animation records, resource handles, and sound channels of the front-end scene playlist.
 */

#include "common/sceneanimation.h"
#include "n64/audio/sound.h"

/** Playlist animation count. */
enum {
    SCENE_PLAYLIST_ANIMATION_COUNT = 7 /*!< Loaded playlist animations. */
};

/** Resource and allocation record of one loaded playlist animation. */
typedef struct {
    u32 resourceId;             /*!< Resource loaded as the animation data. */
    u16 stateHandle;            /*!< Movable handle of the SceneAnimationRenderState allocation. */
    u16 dataHandle;             /*!< Movable handle of the loaded animation data. */
    SceneAnimationState *state; /*!< Resolved pointer of the state allocation. */
} ScenePlaylistAnimationEntry;

/**
 * Seven playlist animations, loaded by InitializeScenePlaylistPresentation.
 * @ghidraAddress USA: 0x8010b6cc
 */
extern ScenePlaylistAnimationEntry g_adScenePlaylistAnimations[SCENE_PLAYLIST_ANIMATION_COUNT];

/**
 * State of the overlay animation that loops over every playlist entry.
 * @ghidraAddress USA: 0x8017a91c
 */
extern SceneAnimationState *g_pScenePlaylistOverlayAnimationState;

/**
 * Movable handle of the overlay animation state allocation.
 * @ghidraAddress USA: 0x8017a918
 */
extern u16 g_wScenePlaylistOverlayAnimationStateHandle;

/**
 * Movable handle of the overlay animation data, resource 49.
 * @ghidraAddress USA: 0x8017a91a
 */
extern u16 g_wScenePlaylistOverlayAnimationDataHandle;

/**
 * Movable handle of the entry sprite resource, resource 24.
 * @ghidraAddress USA: 0x8017a920
 */
extern u16 g_wScenePlaylistEntrySpriteHandle;

/**
 * Movable handle of the overlay sprite resource, resource 45.
 * @ghidraAddress USA: 0x8017a922
 */
extern u16 g_wScenePlaylistOverlaySpriteHandle;

/**
 * Movable handle of the eight playlist sound channels.
 * @ghidraAddress USA: 0x8017a924
 */
extern u16 g_wScenePlaylistSoundChannelsHandle;

/**
 * Non-zero when the front end returns from a race with saved race settings. It enables the
 * playlist text clock and the sequence repeat, and the playlist release clears it.
 * @ghidraAddress USA: 0x8010b800
 */
extern u32 g_dwFrontendSessionInitializationMarker;

/**
 * Release the playlist animations, overlay, sprites, and sound channels.
 * Release slot kinds and both handles of every animation and the overlay, free the sprite
 * handles, stop the sounds, free the channels, restore the heap checkpoint, and clear the
 * background renderer and the front-end session marker.
 * @ghidraAddress USA: 0x800d7a68
 */
void ReleaseScenePlaylistPresentation(void);

/** Pitch, volume, and pan controls of one playlist sound channel. */
typedef struct {
    s32 soundId;             /*!< Queued sound token, or SCENE_PLAYLIST_SOUND_INACTIVE. */
    f32 basePitchMultiplier; /*!< Filtered pitch from the motion of the sound slot. */
    f32 baseVolumeFixed16;   /*!< Filtered volume before distance attenuation. */
    f32 dopplerMultiplier;   /*!< Filtered Doppler pitch multiplier. */
    f32 pitchMultiplier;     /*!< Applied pitch, the base pitch times the Doppler multiplier. */
    f32 volumeFixed16;       /*!< Applied volume in units of 1/65536, clamped when applied. */
    s32 pan;                 /*!< Applied pan from zero through 127, with 64 at the centre. */
} ScenePlaylistSoundChannel;

/** Sound channel count and inactive token. */
enum {
    SCENE_PLAYLIST_SOUND_CHANNEL_COUNT = 8, /*!< Channels, two banks of four. */
    SCENE_PLAYLIST_SOUND_INACTIVE = -1      /*!< Token of a channel without a queued sound. */
};

/**
 * Eight playlist sound channels in the allocation of g_wScenePlaylistSoundChannelsHandle.
 * @ghidraAddress USA: 0x8017a928
 */
extern ScenePlaylistSoundChannel *g_pScenePlaylistSoundChannels;

/**
 * Initialise, update, fade, or release one playlist sound channel.
 * @param event Sound callback event: start, update, or release.
 * @param slot Writable active sound-effect slot.
 * @param userData1 ScenePlaylistSoundChannel pointer passed as a 32-bit callback word, or zero
 * to fade an outgoing slot.
 * @param userData2 Unused callback word.
 * @return Minus one when an outgoing slot has faded to silence; zero otherwise.
 * @pre A nonzero userData1 points to a writable playlist channel.
 * @ghidraAddress USA: 0x800daef8
 */
s32 HandleScenePlaylistSoundChannel(s32 event, SoundEffectSlot *slot, u32 userData1, u32 userData2);

/**
 * Clear the callback payload of every queued playlist sound and mark its channel inactive.
 * @ghidraAddress USA: 0x800da6bc
 */
void StopScenePlaylistSounds(void);

#endif
