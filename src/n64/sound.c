#include "sound.h"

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
    g_nRequestedMusicSequenceIndex = -1;
    if (state && state != 4) {
        g_nMusicPlaybackControllerState = 3;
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
