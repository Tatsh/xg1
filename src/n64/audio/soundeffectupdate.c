#include "n64/audio/soundeffectupdate.h"

#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) <= (b) ? (b) : (a))

void UpdateSoundEffectSlots(void) {
    u8 changes[SOUND_EFFECT_SLOT_COUNT];
    SoundEffectSlot *slot;
    SoundEffectSlot *pending;
    SoundEffectSlot *available;
    f32 pitch;
    s32 volume;
    s32 pan;
    s32 effectsMix;
    s32 priority;
    s32 soundId;

    s32 index;
    /* The last pass reuses the free slot index for the change mask. */
    s32 slotValue;

    for (index = 0; index < SOUND_EFFECT_SLOT_COUNT; index++) {
        changes[index] = g_nSoundEffectVolumeRefreshRequested ? SOUND_EFFECT_CHANGE_VOLUME : 0;
    }
    g_nSoundEffectVolumeRefreshRequested = 0;
    for (index = 0; index < SOUND_EFFECT_SLOT_COUNT; index++) {
        slot = &g_adActiveSoundEffectSlots[index];
        if (slot->state == SOUND_EFFECT_SLOT_PLAYING || slot->state == SOUND_EFFECT_SLOT_STOPPING) {
            alSndpSetSound(g_pSoundEffectsPlayer, slot->soundId);
            if (alSndpGetState(g_pSoundEffectsPlayer) == AL_STOPPED) {
                alSndpDeallocate(g_pSoundEffectsPlayer, slot->soundId);
                if (slot->callback) {
                    slot->callback(
                        SOUND_EFFECT_CALLBACK_RELEASE, slot, slot->userData1, slot->userData2);
                }
                slot->state = SOUND_EFFECT_SLOT_FREE;
            }
        } else if (slot->state == SOUND_EFFECT_SLOT_STOP_REQUESTED) {
            alSndpSetSound(g_pSoundEffectsPlayer, slot->soundId);
            alSndpStop(g_pSoundEffectsPlayer);
            slot->state = SOUND_EFFECT_SLOT_STOPPING;
        }
    }
    for (index = 0; index < SOUND_EFFECT_SLOT_COUNT; index++) {
        pending = &g_adPendingSoundEffectSlots[index];
        if (pending->state != SOUND_EFFECT_SLOT_PENDING) {
            continue;
        }
        available = 0;
        for (slotValue = 0; slotValue < SOUND_EFFECT_SLOT_COUNT; slotValue++) {
            if (g_adActiveSoundEffectSlots[slotValue].state == SOUND_EFFECT_SLOT_FREE) {
                available = &g_adActiveSoundEffectSlots[slotValue];
                break;
            }
        }
        if (!available ||
            (soundId = alSndpAllocate(g_pSoundEffectsPlayer,
                                      g_pSoundEffectInstrument->sounds[pending->sample])) < 0) {
            if (pending->callback) {
                pending->callback(
                    SOUND_EFFECT_CALLBACK_RELEASE, pending, pending->userData1, pending->userData2);
            }
        } else {
            *available = *pending;
            available->state = SOUND_EFFECT_SLOT_PLAYING;
            available->soundId = soundId;
            if (available->callback) {
                available->callback(SOUND_EFFECT_CALLBACK_START,
                                    available,
                                    available->userData1,
                                    available->userData2);
            }
            changes[slotValue] = SOUND_EFFECT_CHANGE_ALL;
        }
        pending->state = SOUND_EFFECT_SLOT_FREE;
    }
    for (index = 0; index < SOUND_EFFECT_SLOT_COUNT; index++) {
        slot = &g_adActiveSoundEffectSlots[index];
        if (g_nStopAllSoundEffects) {
            if (slot->state == SOUND_EFFECT_SLOT_PLAYING) {
                alSndpSetSound(g_pSoundEffectsPlayer, slot->soundId);
                alSndpStop(g_pSoundEffectsPlayer);
                slot->state = SOUND_EFFECT_SLOT_STOPPING;
            }
        } else if (slot->state == SOUND_EFFECT_SLOT_PLAYING && slot->callback) {
            pitch = slot->pitchMultiplier;
            volume = slot->volumeFixed16;
            pan = slot->pan;
            effectsMix = slot->effectsMix;
            priority = slot->priority;
            if (slot->callback(
                    SOUND_EFFECT_CALLBACK_UPDATE, slot, slot->userData1, slot->userData2)) {
                alSndpSetSound(g_pSoundEffectsPlayer, slot->soundId);
                alSndpStop(g_pSoundEffectsPlayer);
                slot->state = SOUND_EFFECT_SLOT_STOPPING;
            } else {
                if (__builtin_fabsf(pitch - slot->pitchMultiplier) >
                    SOUND_EFFECT_PITCH_CHANGE_THRESHOLD) {
                    changes[index] |= SOUND_EFFECT_CHANGE_PITCH;
                    if (pitch < slot->pitchMultiplier) {
                        slot->pitchMultiplier =
                            pitch + MIN(SOUND_EFFECT_PITCH_STEP, slot->pitchMultiplier - pitch);
                    } else {
                        slot->pitchMultiplier =
                            pitch - MIN(SOUND_EFFECT_PITCH_STEP, pitch - slot->pitchMultiplier);
                    }
                }
                if (volume != slot->volumeFixed16) {
                    changes[index] |= SOUND_EFFECT_CHANGE_VOLUME;
                    if (volume < slot->volumeFixed16) {
                        slot->volumeFixed16 =
                            volume + MIN(SOUND_EFFECT_VOLUME_STEP, slot->volumeFixed16 - volume);
                    } else {
                        slot->volumeFixed16 =
                            volume - MIN(SOUND_EFFECT_VOLUME_STEP, volume - slot->volumeFixed16);
                    }
                }
                if (pan != slot->pan) {
                    changes[index] |= SOUND_EFFECT_CHANGE_PAN;
                }
                if (effectsMix != slot->effectsMix) {
                    changes[index] |= SOUND_EFFECT_CHANGE_MIX;
                }
                if (priority != slot->priority) {
                    changes[index] |= SOUND_EFFECT_CHANGE_PRIORITY;
                }
            }
        }
    }
    for (index = 0; index < SOUND_EFFECT_SLOT_COUNT; index++) {
        slot = &g_adActiveSoundEffectSlots[index];
        slotValue = changes[index];
        if (slot->state == SOUND_EFFECT_SLOT_PLAYING && slotValue) {
            alSndpSetSound(g_pSoundEffectsPlayer, slot->soundId);
            if (slotValue & SOUND_EFFECT_CHANGE_PITCH) {
                f32 outputPitch = slot->pitchMultiplier * g_awSoundEffectSampleRates[slot->sample] *
                                  SOUND_EFFECT_SAMPLE_RATE_SCALE;
                alSndpSetPitch(
                    g_pSoundEffectsPlayer,
                    MAX(MIN(outputPitch, SOUND_EFFECT_PITCH_MAXIMUM), SOUND_EFFECT_PITCH_MINIMUM));
            }
            if (slotValue & SOUND_EFFECT_CHANGE_VOLUME) {
                if (slot->sample == SOUND_EFFECT_MENU_NAVIGATE ||
                    slot->sample == SOUND_EFFECT_MENU_ACCEPT) {
                    alSndpSetVol(
                        g_pSoundEffectsPlayer,
                        MAX(MIN((g_nConfiguredSoundEffectVolume * SOUND_EFFECT_VOLUME_GAIN) *
                                    slot->volumeFixed16 * SOUND_EFFECT_VOLUME_CONVERSION,
                                SOUND_EFFECT_VOLUME_MAXIMUM),
                            0.0));
                } else {
                    alSndpSetVol(
                        g_pSoundEffectsPlayer,
                        MAX(MIN((g_nGeneralSoundEffectVolumeScale * SOUND_EFFECT_VOLUME_GAIN) *
                                    slot->volumeFixed16 * SOUND_EFFECT_VOLUME_CONVERSION,
                                SOUND_EFFECT_VOLUME_MAXIMUM),
                            0.0));
                }
            }
            if (slotValue & SOUND_EFFECT_CHANGE_PAN) {
                alSndpSetPan(g_pSoundEffectsPlayer,
                             MAX(MIN(slot->pan, SOUND_EFFECT_CONTROL_MAXIMUM), 0));
            }
            if (slotValue & SOUND_EFFECT_CHANGE_MIX) {
                alSndpSetFXMix(g_pSoundEffectsPlayer,
                               MAX(MIN(slot->effectsMix, SOUND_EFFECT_CONTROL_MAXIMUM), 0));
            }
            if (slotValue & SOUND_EFFECT_CHANGE_PRIORITY) {
                alSndpSetPriority(g_pSoundEffectsPlayer,
                                  slot->soundId,
                                  MAX(MIN(slot->priority, SOUND_EFFECT_CONTROL_MAXIMUM), 0));
            }
            if (slotValue & SOUND_EFFECT_CHANGE_PLAY) {
                alSndpPlay(g_pSoundEffectsPlayer);
            }
        }
    }
    g_nStopAllSoundEffects = 0;
}
