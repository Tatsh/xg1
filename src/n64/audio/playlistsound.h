#ifndef XG1_PLAYLISTSOUND_H
#define XG1_PLAYLISTSOUND_H

/**
 * @file
 * Pitch, volume, Doppler, and pan of the sound channels of a scene playlist animation, derived
 * from the motion of its sound slots relative to its camera slot.
 */

#include "common/animationorientation.h"
#include "n64/scene/sceneplaylist.h"

/** Slot counts, slot kinds, and the stationary ramp of the scene playlist sounds. */
enum {
    SCENE_PLAYLIST_SLOT_COUNT = 24,           /*!< Number of animation slots of a playlist entry. */
    SCENE_PLAYLIST_SPATIAL_CHANNEL_COUNT = 4, /*!< Sound channels that one call updates. */
    SCENE_PLAYLIST_CAMERA_KIND = 1,           /*!< Kind of the slot that supplies the listener. */
    SCENE_PLAYLIST_FIRST_SOUND_KIND = 11,     /*!< Lowest kind of a slot that emits a sound. */
    SCENE_PLAYLIST_LAST_SOUND_KIND = 21,      /*!< Highest kind of a slot that emits a sound. */
    /** Playlist entry whose stationary sound slots ramp their pitch and volume from frame zero. */
    SCENE_PLAYLIST_STATIONARY_RAMP_ENTRY = 1,
    SCENE_PLAYLIST_STATIONARY_RAMP_FRAME_LIMIT = 31, /*!< First frame after the stationary ramp. */
    PLAYLIST_SOUND_RAMP_VOLUME_GAIN = 2 /*!< Multiplier of the stationary volume ramp rate. */
};

/** Incomplete 0xe58-byte view of a 0xf48-byte allocation; do not copy or stride this prefix. */
typedef struct {
    SceneAnimationState state; /*!< Animation state with the frame of the ramp, at 0x0. */
    SceneAnimationSlot slots[SCENE_PLAYLIST_SLOT_COUNT]; /*!< Slots after the state. */
} ScenePlaylistAnimationPrefixCandidate;

/** Speed per frame above which a sound slot takes its pitch and volume from its motion.
 * @ghidraAddress USA: 0x8009df98 */
#define PLAYLIST_SOUND_MOTION_THRESHOLD 1.0
/** Unit pitch multiplier, added to the ramp and Doppler terms.
 * @ghidraAddress USA: 0x8009df98 */
#define PLAYLIST_SOUND_PITCH_UNITY 1.0
/** Upper clamp of the motion, ramp, and final pitch multipliers.
 * @ghidraAddress USA: 0x8009dfa0 */
#define PLAYLIST_SOUND_PITCH_MAXIMUM 2.0
/** Weight of the new value in the smoothing of pitch, volume, and Doppler.
 * @ghidraAddress USA: 0x8009dfa8 */
#define PLAYLIST_SOUND_FILTER_NEW_WEIGHT 0.1
/** Lower clamp of the motion and final pitch multipliers.
 * @ghidraAddress USA: 0x8009dfa8 */
#define PLAYLIST_SOUND_MOTION_PITCH_MINIMUM 0.1
/** Upper clamp of the motion volume, unit volume in 16.16 fixed point.
 * @ghidraAddress USA: 0x8009dfb0 */
#define PLAYLIST_SOUND_VOLUME_MAXIMUM 65536.0
/** Weight of the previous value in the smoothing of pitch, volume, and Doppler.
 * @ghidraAddress USA: 0x8009dfb8 */
#define PLAYLIST_SOUND_FILTER_OLD_WEIGHT 0.9
/** Upper clamp of the Doppler multiplier.
 * @ghidraAddress USA: 0x8009dfc0 */
#define PLAYLIST_SOUND_DOPPLER_MAXIMUM 1.5
/** Pitch multiplier per unit of speed per frame.
 * @ghidraAddress USA: 0x8009dfc8 */
#define PLAYLIST_SOUND_MOTION_PITCH_SCALE (1.0 / 256.0)
/** Pitch added after the clamp of the motion pitch.
 * @ghidraAddress USA: 0x8009dfe0 */
#define PLAYLIST_SOUND_MOTION_PITCH_BIAS 0.75
/** 16.16 volume per unit of speed per frame.
 * @ghidraAddress USA: 0x8009dfe8 */
#define PLAYLIST_SOUND_MOTION_VOLUME_SCALE 16384.0
/** Pitch multiplier added per frame of the stationary ramp.
 * @ghidraAddress USA: 0x8009dff8 */
#define PLAYLIST_SOUND_RAMP_PITCH_SCALE (1.0 / 120.0)
/** Lower clamp of the stationary ramp pitch.
 * @ghidraAddress USA: 0x8009e000 */
#define PLAYLIST_SOUND_RAMP_PITCH_MINIMUM 0.5
/** Unit 16.16 volume in single precision, the scale and upper clamp of the ramp volume.
 * @ghidraAddress USA: 0x8009e00c */
#define PLAYLIST_SOUND_VOLUME_MAXIMUM_FLOAT 65536.0f
/** Fraction of unit volume per frame of the stationary ramp, before the ramp gain.
 * @ghidraAddress USA: 0x8009e010 */
#define PLAYLIST_SOUND_RAMP_VOLUME_RATE (1.0f / 30.0f)
/** Distance from the camera at which the volume of a sound falls to zero.
 * @ghidraAddress USA: 0x8009e020 */
#define PLAYLIST_SOUND_AUDIBLE_DISTANCE 16384.0
/** Scale of the remaining audible distance in the volume falloff.
 * @ghidraAddress USA: 0x8009e028 */
#define PLAYLIST_SOUND_DISTANCE_VOLUME_SCALE (1.0 / 32768.0)
/** Doppler multiplier per unit of radial relative speed per frame.
 * @ghidraAddress USA: 0x8009e030 */
#define PLAYLIST_SOUND_DOPPLER_SCALE (1.0 / 384.0)
/** Lower clamp of the Doppler multiplier.
 * @ghidraAddress USA: 0x8009e038 */
#define PLAYLIST_SOUND_DOPPLER_MINIMUM 0.5
/** Centre pan, and the pan displacement of a sound directly to one side of the camera.
 * @ghidraAddress USA: 0x8009e048 */
#define PLAYLIST_SOUND_PAN_CENTER 64.0f
/** Upper clamp of the pan. */
#define PLAYLIST_SOUND_PAN_MAXIMUM 127.0f
/** Base pitch and Doppler multipliers of a channel without a sound slot.
 * @ghidraAddress USA: 0x8009e050 */
#define PLAYLIST_SOUND_IDLE_PITCH 1.0f
/** 16.16 volume removed per call from a channel without a sound slot.
 * @ghidraAddress USA: 0x8009e054 */
#define PLAYLIST_SOUND_FADE_STEP 1024.0f

/**
 * Update the sound channels from the active sound slots of a playlist animation.
 * The first active camera slot supplies the listener. Each active slot of a sound kind, in slot
 * order, takes the next of the four channels and updates it while it moves or ramps. Channels
 * without a slot, and every channel when the animation is null or lacks a camera slot, fade their
 * volumes by 1024 per call. Callers pass a blend fraction in the unused third argument.
 * @param animation The playlist animation, or null.
 * @param channels Four sound channels to update.
 * @param unusedBlendFixed16 16.16 blend fraction of the entry, not read.
 * @ghidraAddress USA: 0x800da73c
 */
void UpdateScenePlaylistSpatialSoundParameters(ScenePlaylistAnimationPrefixCandidate *animation,
                                               ScenePlaylistSoundChannel *channels,
                                               s32 unusedBlendFixed16);

#endif
