#include "n64/sound.h"

void SetGeneralSoundEffectVolumeScale(s32 volume) {
    g_nGeneralSoundEffectVolumeScale = volume;
    g_nSoundEffectVolumeRefreshRequested = 1;
}

void RequestStopAllSoundEffects(void) {
    g_nStopAllSoundEffects = 1;
}
