#include "sound.h"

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
