#include "n64/audio/sound.h"

enum {
    CALLBACK_SOUND_DEFAULT_VOLUME_FIXED16 = 0x10000,
    CALLBACK_SOUND_DEFAULT_PAN = 64,
    CALLBACK_SOUND_DEFAULT_PRIORITY = 120
};

#define CALLBACK_SOUND_DEFAULT_PITCH 1.0f

s32 QueueCallbackSoundEffect(s32 sample,
                             SoundEffectSlotCallback *callback,
                             u32 userData1,
                             u32 userData2) {
    SoundEffectSlot *slot;
    s32 index;
    s32 token;
    s32 *nextToken;
    f32 pitch;
    s32 volume;
    s32 pan;
    s32 priority;

    pitch = CALLBACK_SOUND_DEFAULT_PITCH;
    volume = CALLBACK_SOUND_DEFAULT_VOLUME_FIXED16;
    pan = CALLBACK_SOUND_DEFAULT_PAN;
    priority = CALLBACK_SOUND_DEFAULT_PRIORITY;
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
        slot->pitchMultiplier = pitch;
        slot->volumeFixed16 = volume;
        slot->pan = pan;
        slot->effectsMix = 0;
        slot->priority = priority;
        slot->callback = callback;
        slot->userData1 = userData1;
        slot->userData2 = userData2;
        slot->requestToken = token;
        slot->state = SOUND_EFFECT_SLOT_PENDING;
        break;
    }
    return token;
}
