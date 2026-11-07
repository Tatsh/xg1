#include "sound.h"

void ClearSoundEffectUserData(s32 identifier) {
    s32 index;

    for (index = 0; index < SOUND_EFFECT_SLOT_COUNT; index++) {
        if (g_adActiveSoundEffectSlots[index].requestToken == identifier &&
            g_adActiveSoundEffectSlots[index].state != SOUND_EFFECT_SLOT_FREE) {
            g_adActiveSoundEffectSlots[index].userData1 = 0;
            g_adActiveSoundEffectSlots[index].userData2 = 0;
            return;
        }
    }
    for (index = 0; index < SOUND_EFFECT_SLOT_COUNT; index++) {
        if (g_adPendingSoundEffectSlots[index].requestToken == identifier &&
            g_adPendingSoundEffectSlots[index].state != SOUND_EFFECT_SLOT_FREE) {
            g_adPendingSoundEffectSlots[index].state = SOUND_EFFECT_SLOT_FREE;
            return;
        }
    }
}

void StopSoundEffectRequest(s32 identifier) {
    s32 index;

    for (index = 0; index < SOUND_EFFECT_SLOT_COUNT; index++) {
        if (g_adActiveSoundEffectSlots[index].requestToken == identifier &&
            g_adActiveSoundEffectSlots[index].state == SOUND_EFFECT_SLOT_PLAYING) {
            g_adActiveSoundEffectSlots[index].state = SOUND_EFFECT_SLOT_STOP_REQUESTED;
            return;
        }
    }
    for (index = 0; index < SOUND_EFFECT_SLOT_COUNT; index++) {
        if (g_adPendingSoundEffectSlots[index].requestToken == identifier &&
            g_adPendingSoundEffectSlots[index].state != SOUND_EFFECT_SLOT_FREE) {
            g_adPendingSoundEffectSlots[index].state = SOUND_EFFECT_SLOT_FREE;
            return;
        }
    }
}
