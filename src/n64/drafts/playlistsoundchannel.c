#include "n64/sceneplaylist.h"

enum { PLAYLIST_CHANNEL_CENTER_PAN = 64, PLAYLIST_CHANNEL_FADE_STEP = 1024 };

#define PLAYLIST_CHANNEL_PITCH_ONE 1.0f
#define PLAYLIST_CHANNEL_MAX_VOLUME 65536.0f
#define PLAYLIST_CHANNEL_MIN(a, b) ((a) <= (b) ? (a) : (b))

s32 HandleScenePlaylistSoundChannel(s32 event,
                                    SoundEffectSlot *slot,
                                    u32 userData1,
                                    u32 userData2) {
    ScenePlaylistSoundChannel *channel = (ScenePlaylistSoundChannel *)userData1;
    s32 faded;

    switch ((u32)event) {
    case SOUND_EFFECT_CALLBACK_START:
        slot->volumeFixed16 = 0;
        slot->pan = PLAYLIST_CHANNEL_CENTER_PAN;
        slot->effectsMix = 0;
        slot->pitchMultiplier = PLAYLIST_CHANNEL_PITCH_ONE;
        break;

    case SOUND_EFFECT_CALLBACK_RELEASE:
        if (channel) {
            channel->soundId = SCENE_PLAYLIST_SOUND_INACTIVE;
        }
        break;

    case SOUND_EFFECT_CALLBACK_UPDATE:
        if (channel) {
            slot->pitchMultiplier = channel->pitchMultiplier;
            slot->volumeFixed16 =
                PLAYLIST_CHANNEL_MIN(channel->volumeFixed16, PLAYLIST_CHANNEL_MAX_VOLUME) <= 0.0f ?
                    0 :
                    (s32)PLAYLIST_CHANNEL_MIN(channel->volumeFixed16, PLAYLIST_CHANNEL_MAX_VOLUME);
            slot->pan = channel->pan;
        } else {
            faded = slot->volumeFixed16 < PLAYLIST_CHANNEL_FADE_STEP ?
                        0 :
                        slot->volumeFixed16 - PLAYLIST_CHANNEL_FADE_STEP;
            slot->volumeFixed16 = faded;
            if (faded <= 0) {
                return -1;
            }
        }
        break;
    }
    return 0;
}
