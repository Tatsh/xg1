#include "n64/scene/sceneplaylist.h"

#include "n64/audio/sound.h"

void StopScenePlaylistSounds(void) {
    s32 index;

    for (index = 0; index < SCENE_PLAYLIST_SOUND_CHANNEL_COUNT; ++index) {
        if (g_pScenePlaylistSoundChannels[index].soundId >= 0) {
            ClearSoundEffectUserData(g_pScenePlaylistSoundChannels[index].soundId);
            g_pScenePlaylistSoundChannels[index].soundId = SCENE_PLAYLIST_SOUND_INACTIVE;
        }
    }
}
