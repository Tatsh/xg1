#include "sound.h"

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
