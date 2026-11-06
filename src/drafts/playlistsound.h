#ifndef XG1_PLAYLISTSOUND_DRAFT_H
#define XG1_PLAYLISTSOUND_DRAFT_H

#include "animationorientation.h"
#include "sceneplaylist.h"

enum {
    SCENE_PLAYLIST_SLOT_COUNT = 24,
    SCENE_PLAYLIST_SPATIAL_CHANNEL_COUNT = 4,
    SCENE_PLAYLIST_CAMERA_KIND = 1,
    SCENE_PLAYLIST_FIRST_SOUND_KIND = 11,
    SCENE_PLAYLIST_LAST_SOUND_KIND = 21,
    SCENE_PLAYLIST_STATIONARY_RAMP_ENTRY = 1,
    SCENE_PLAYLIST_STATIONARY_RAMP_FRAME_LIMIT = 31,
    PLAYLIST_SOUND_RAMP_VOLUME_GAIN = 2
};

/* Incomplete 0xe58-byte view of a 0xf48-byte allocation; do not copy or stride this prefix. */
typedef struct {
    SceneAnimationState state;
    SceneAnimationSlot slots[SCENE_PLAYLIST_SLOT_COUNT];
} ScenePlaylistAnimationPrefixCandidate;

/** @ghidraAddress USA: 0x8009df98 */
#define PLAYLIST_SOUND_MOTION_THRESHOLD 1.0
/** @ghidraAddress USA: 0x8009df98 */
#define PLAYLIST_SOUND_PITCH_UNITY 1.0
/** @ghidraAddress USA: 0x8009dfa0 */
#define PLAYLIST_SOUND_PITCH_MAXIMUM 2.0
/** @ghidraAddress USA: 0x8009dfa8 */
#define PLAYLIST_SOUND_FILTER_NEW_WEIGHT 0.1
/** @ghidraAddress USA: 0x8009dfa8 */
#define PLAYLIST_SOUND_MOTION_PITCH_MINIMUM 0.1
/** @ghidraAddress USA: 0x8009dfb0 */
#define PLAYLIST_SOUND_VOLUME_MAXIMUM 65536.0
/** @ghidraAddress USA: 0x8009dfb8 */
#define PLAYLIST_SOUND_FILTER_OLD_WEIGHT 0.9
/** @ghidraAddress USA: 0x8009dfc0 */
#define PLAYLIST_SOUND_DOPPLER_MAXIMUM 1.5
/** @ghidraAddress USA: 0x8009dfc8 */
#define PLAYLIST_SOUND_MOTION_PITCH_SCALE (1.0 / 256.0)
/** @ghidraAddress USA: 0x8009dfe0 */
#define PLAYLIST_SOUND_MOTION_PITCH_BIAS 0.75
/** @ghidraAddress USA: 0x8009dfe8 */
#define PLAYLIST_SOUND_MOTION_VOLUME_SCALE 16384.0
/** @ghidraAddress USA: 0x8009dff8 */
#define PLAYLIST_SOUND_RAMP_PITCH_SCALE (1.0 / 120.0)
/** @ghidraAddress USA: 0x8009e000 */
#define PLAYLIST_SOUND_RAMP_PITCH_MINIMUM 0.5
/** @ghidraAddress USA: 0x8009e00c */
#define PLAYLIST_SOUND_VOLUME_MAXIMUM_FLOAT 65536.0f
/** @ghidraAddress USA: 0x8009e010 */
#define PLAYLIST_SOUND_RAMP_VOLUME_RATE (1.0f / 30.0f)
/** @ghidraAddress USA: 0x8009e020 */
#define PLAYLIST_SOUND_AUDIBLE_DISTANCE 16384.0
/** @ghidraAddress USA: 0x8009e028 */
#define PLAYLIST_SOUND_DISTANCE_VOLUME_SCALE (1.0 / 32768.0)
/** @ghidraAddress USA: 0x8009e030 */
#define PLAYLIST_SOUND_DOPPLER_SCALE (1.0 / 384.0)
/** @ghidraAddress USA: 0x8009e038 */
#define PLAYLIST_SOUND_DOPPLER_MINIMUM 0.5
/** @ghidraAddress USA: 0x8009e048 */
#define PLAYLIST_SOUND_PAN_CENTER 64.0f
#define PLAYLIST_SOUND_PAN_MAXIMUM 127.0f
/** @ghidraAddress USA: 0x8009e050 */
#define PLAYLIST_SOUND_IDLE_PITCH 1.0f
/** @ghidraAddress USA: 0x8009e054 */
#define PLAYLIST_SOUND_FADE_STEP 1024.0f

/**
 * Callers pass a blend fraction in the unused third argument.
 * @stub Exact instruction matching remains unfinished.
 * @ghidraAddress USA: 0x800da73c
 */
void UpdateScenePlaylistSpatialSoundParameters(ScenePlaylistAnimationPrefixCandidate *animation,
                                               ScenePlaylistSoundChannel *channels,
                                               s32 unusedBlendFixed16);

#endif
