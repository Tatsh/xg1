#include "n64/audio/sound.h"

void RequestMusicTrack(s32 index) {
    s32 *state;
    s32 previousState;

    if (index > MUSIC_TRACK_LAST) {
        index = MUSIC_TRACK_LAST;
    }
    if (index < MUSIC_TRACK_NONE) {
        index = MUSIC_TRACK_NONE;
    }
    state = &g_nMusicPlaybackControllerState;
    previousState = *state;
    g_nRequestedMusicSequenceIndex = index;
    if (previousState && previousState != MUSIC_PLAYBACK_WAITING_FOR_STOP) {
        *state = MUSIC_PLAYBACK_FADING_OUT;
    }
}

void RequestMusicStop(void) {
    s32 state;

    state = g_nMusicPlaybackControllerState;
    g_nRequestedMusicSequenceIndex = MUSIC_TRACK_NONE;
    if (state && state != MUSIC_PLAYBACK_WAITING_FOR_STOP) {
        g_nMusicPlaybackControllerState = MUSIC_PLAYBACK_FADING_OUT;
    }
}

void SetMusicMasterVolume(s32 volume) {
    g_nMusicVolumeScale = volume;
    g_nMusicVolumeRefreshRequested = 1;
}
