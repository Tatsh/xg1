#include "n64/audio/playlistsound.h"

#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) <= (b) ? (b) : (a))

void UpdateScenePlaylistSpatialSoundParameters(ScenePlaylistAnimationPrefixCandidate *animation,
                                               ScenePlaylistSoundChannel *channels,
                                               s32 unusedBlendFixed16) {
    f32 cameraPosition[3];
    f32 cameraForward[3];
    f32 cameraUp[3];
    f32 cameraRight[3];
    f32 cameraVelocity[3];
    f32 position[3];
    f32 velocity[3];
    f32 direction[3];
    f32 relativeVelocity[3];
    SceneAnimationSlot *slot;
    f32 speed;
    f32 pitch;
    f32 volume;
    f32 doppler;
    f32 distance;
    f32 pan;
    s32 slotIndex;
    s32 channelIndex;

    channelIndex = 0;
    if (animation) {
        for (slotIndex = 0; slotIndex < SCENE_PLAYLIST_SLOT_COUNT; slotIndex++) {
            slot = &animation->slots[slotIndex];
            if (slot->active && slot->kind == SCENE_PLAYLIST_CAMERA_KIND) {
                cameraPosition[0] = slot->position[0];
                cameraPosition[1] = slot->position[1];
                cameraPosition[2] = slot->position[2];
                cameraForward[0] = slot->forward[0];
                cameraForward[1] = slot->forward[1];
                cameraForward[2] = slot->forward[2];
                cameraUp[0] = slot->up[0];
                cameraUp[1] = slot->up[1];
                cameraUp[2] = slot->up[2];
                cameraVelocity[0] = slot->position[0] - slot->previousPosition[0];
                cameraVelocity[1] = slot->position[1] - slot->previousPosition[1];
                cameraVelocity[2] = slot->position[2] - slot->previousPosition[2];
                CrossProductWithXAxisFallback(cameraForward, cameraUp, cameraRight);
                NormalizeVectorComponentsOrZero(&cameraRight[0], &cameraRight[1], &cameraRight[2]);
                break;
            }
        }
        if (slotIndex < SCENE_PLAYLIST_SLOT_COUNT) {

            for (slotIndex = 0; slotIndex < SCENE_PLAYLIST_SLOT_COUNT; slotIndex++) {
                slot = &animation->slots[slotIndex];
                if (!slot->active ||
                    (u32)((u16)slot->kind - SCENE_PLAYLIST_FIRST_SOUND_KIND) >
                        SCENE_PLAYLIST_LAST_SOUND_KIND - SCENE_PLAYLIST_FIRST_SOUND_KIND) {
                    continue;
                }
                position[0] = slot->position[0];
                position[1] = slot->position[1];
                position[2] = slot->position[2];
                velocity[0] = slot->position[0] - slot->previousPosition[0];
                velocity[1] = slot->position[1] - slot->previousPosition[1];
                velocity[2] = slot->position[2] - slot->previousPosition[2];
                speed = sqrtf(velocity[0] * velocity[0] + velocity[1] * velocity[1] +
                              velocity[2] * velocity[2]);
                if (speed > PLAYLIST_SOUND_MOTION_THRESHOLD ||
                    (&animation->state ==
                         g_adScenePlaylistAnimations[SCENE_PLAYLIST_STATIONARY_RAMP_ENTRY].state &&
                     (s32)animation->state.frame < SCENE_PLAYLIST_STATIONARY_RAMP_FRAME_LIMIT)) {
                    if (speed > PLAYLIST_SOUND_MOTION_THRESHOLD) {
                        pitch = MAX(MIN(speed * PLAYLIST_SOUND_MOTION_PITCH_SCALE,
                                        PLAYLIST_SOUND_PITCH_MAXIMUM),
                                    PLAYLIST_SOUND_MOTION_PITCH_MINIMUM) +
                                PLAYLIST_SOUND_MOTION_PITCH_BIAS;
                        volume = MAX(MIN(speed * PLAYLIST_SOUND_MOTION_VOLUME_SCALE,
                                         PLAYLIST_SOUND_VOLUME_MAXIMUM),
                                     0.0);
                        channels[channelIndex].basePitchMultiplier =
                            pitch * PLAYLIST_SOUND_FILTER_NEW_WEIGHT +
                            channels[channelIndex].basePitchMultiplier *
                                PLAYLIST_SOUND_FILTER_OLD_WEIGHT;
                        channels[channelIndex].baseVolumeFixed16 =
                            volume * PLAYLIST_SOUND_FILTER_NEW_WEIGHT +
                            channels[channelIndex].baseVolumeFixed16 *
                                PLAYLIST_SOUND_FILTER_OLD_WEIGHT;
                    } else {
                        channels[channelIndex].basePitchMultiplier =
                            MAX(MIN(((s32)animation->state.frame + animation->state.frameFraction) *
                                            PLAYLIST_SOUND_RAMP_PITCH_SCALE +
                                        PLAYLIST_SOUND_PITCH_UNITY,
                                    PLAYLIST_SOUND_PITCH_MAXIMUM),
                                PLAYLIST_SOUND_RAMP_PITCH_MINIMUM);
                        channels[channelIndex].baseVolumeFixed16 =
                            MAX(MIN(((s32)animation->state.frame + animation->state.frameFraction) *
                                        PLAYLIST_SOUND_VOLUME_MAXIMUM_FLOAT *
                                        PLAYLIST_SOUND_RAMP_VOLUME_GAIN *
                                        PLAYLIST_SOUND_RAMP_VOLUME_RATE,
                                    PLAYLIST_SOUND_VOLUME_MAXIMUM_FLOAT),
                                0.0f);
                    }
                    direction[0] = position[0] - cameraPosition[0];
                    direction[1] = position[1] - cameraPosition[1];
                    direction[2] = position[2] - cameraPosition[2];
                    distance = sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                                     direction[2] * direction[2]);
                    channels[channelIndex].volumeFixed16 =
                        channels[channelIndex].baseVolumeFixed16 *
                        MAX(0.0, PLAYLIST_SOUND_AUDIBLE_DISTANCE - distance) *
                        PLAYLIST_SOUND_DISTANCE_VOLUME_SCALE;
                    relativeVelocity[0] = cameraVelocity[0] - velocity[0];
                    relativeVelocity[1] = cameraVelocity[1] - velocity[1];
                    relativeVelocity[2] = cameraVelocity[2] - velocity[2];
                    NormalizeVectorComponentsOrZero(&direction[0], &direction[1], &direction[2]);
                    doppler = DotProduct3(direction, relativeVelocity);
                    doppler =
                        MAX(MIN(doppler * PLAYLIST_SOUND_DOPPLER_SCALE + PLAYLIST_SOUND_PITCH_UNITY,
                                PLAYLIST_SOUND_DOPPLER_MAXIMUM),
                            PLAYLIST_SOUND_DOPPLER_MINIMUM);
                    channels[channelIndex].dopplerMultiplier =
                        doppler * PLAYLIST_SOUND_FILTER_NEW_WEIGHT +
                        channels[channelIndex].dopplerMultiplier * PLAYLIST_SOUND_FILTER_OLD_WEIGHT;
                    channels[channelIndex].pitchMultiplier =
                        MAX(MIN(channels[channelIndex].basePitchMultiplier *
                                    channels[channelIndex].dopplerMultiplier,
                                PLAYLIST_SOUND_PITCH_MAXIMUM),
                            PLAYLIST_SOUND_MOTION_PITCH_MINIMUM);
                    pan = DotProduct3(direction, cameraRight) * PLAYLIST_SOUND_PAN_CENTER;
                    channels[channelIndex].pan =
                        MAX(MIN(PLAYLIST_SOUND_PAN_CENTER - pan, PLAYLIST_SOUND_PAN_MAXIMUM), 0.0f);
                }
                channelIndex++;

                if (channelIndex >= SCENE_PLAYLIST_SPATIAL_CHANNEL_COUNT) {
                    break;
                }
            }
        }
    }
    for (; channelIndex < SCENE_PLAYLIST_SPATIAL_CHANNEL_COUNT; channelIndex++) {
        channels[channelIndex].basePitchMultiplier = PLAYLIST_SOUND_IDLE_PITCH;
        channels[channelIndex].dopplerMultiplier = PLAYLIST_SOUND_IDLE_PITCH;
        channels[channelIndex].baseVolumeFixed16 =
            channels[channelIndex].baseVolumeFixed16 >= PLAYLIST_SOUND_FADE_STEP ?
                channels[channelIndex].baseVolumeFixed16 - PLAYLIST_SOUND_FADE_STEP :
                0.0f;
        channels[channelIndex].volumeFixed16 =
            channels[channelIndex].volumeFixed16 >= PLAYLIST_SOUND_FADE_STEP ?
                channels[channelIndex].volumeFixed16 - PLAYLIST_SOUND_FADE_STEP :
                0.0f;
    }
}
