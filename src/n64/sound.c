#include "n64/sound.h"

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

void PlaySpatialSound(f32 x,
                      f32 y,
                      f32 z,
                      f32 velocityX,
                      f32 velocityY,
                      f32 velocityZ,
                      s32 sample,
                      s32 listenerIndex) {
    PlaySpatialSoundWithParameters(x,
                                   y,
                                   z,
                                   velocityX,
                                   velocityY,
                                   velocityZ,
                                   sample,
                                   listenerIndex,
                                   SOUND_VOLUME_UNITY_FIXED16);
}

void RequestMusicStop(void) {
    s32 state;

    state = g_nMusicPlaybackControllerState;
    g_nRequestedMusicSequenceIndex = MUSIC_TRACK_NONE;
    if (state && state != MUSIC_PLAYBACK_WAITING_FOR_STOP) {
        g_nMusicPlaybackControllerState = MUSIC_PLAYBACK_FADING_OUT;
    }
}

void RequestStopAllSoundEffects(void) {
    g_nStopAllSoundEffects = 1;
}

void SetMusicMasterVolume(s32 volume) {
    g_nMusicVolumeScale = volume;
    g_nMusicVolumeRefreshRequested = 1;
}

void SetGeneralSoundEffectVolumeScale(s32 volume) {
    g_nGeneralSoundEffectVolumeScale = volume;
    g_nSoundEffectVolumeRefreshRequested = 1;
}
