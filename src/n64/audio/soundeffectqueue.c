#include "n64/audio/sound.h"

s32 QueueSoundEffectWithControls(
    s32 sample, f32 pitchMultiplier, s32 volumeFixed16, s32 pan, s32 effectsMix) {
    SoundEffectSlot *slot;
    s32 index;
    s32 token;
    s32 *nextToken;
    s32 priority;

    priority = g_abSoundEffectDefaultPriorities[sample];
    token = -1;
    for (index = 0; index < SOUND_EFFECT_SLOT_COUNT; index++) {
        slot = &g_adPendingSoundEffectSlots[index];
        if (slot->state != SOUND_EFFECT_SLOT_FREE) {
            continue;
        }
        token = g_nNextSoundEffectRequestToken;
        if (++g_nNextSoundEffectRequestToken <= 0) {
            nextToken = &g_nNextSoundEffectRequestToken;
            *nextToken = 1;
        }
        if (sample > SOUND_EFFECT_SAMPLE_MAX_INDEX) {
            sample = SOUND_EFFECT_SAMPLE_MAX_INDEX;
        }
        if (sample < 0) {
            sample = 0;
        }
        slot->sample = sample;
        slot->pitchMultiplier = pitchMultiplier;
        slot->volumeFixed16 = volumeFixed16;
        slot->pan = pan;
        slot->effectsMix = effectsMix;
        slot->priority = priority;
        slot->callback = 0;
        slot->userData1 = 0;
        slot->userData2 = 0;
        slot->requestToken = token;
        slot->state = SOUND_EFFECT_SLOT_PENDING;
        break;
    }
    return token;
}
