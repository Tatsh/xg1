#ifndef XG1_SCENEPLAYLIST_H
#define XG1_SCENEPLAYLIST_H

#include "ultratypes.h"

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
