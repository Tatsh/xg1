#include "soundeffectupdate.h"

#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) <= (b) ? (b) : (a))

/* @stub Exact instruction matching remains unfinished. */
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
    s16 soundId;
    u8 changed;
    s32 index;
    s32 freeIndex;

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
        for (freeIndex = 0; freeIndex < SOUND_EFFECT_SLOT_COUNT; freeIndex++) {
            if (g_adActiveSoundEffectSlots[freeIndex].state == SOUND_EFFECT_SLOT_FREE) {
                available = &g_adActiveSoundEffectSlots[freeIndex];
                break;
            }
        }
        if (available &&
            (soundId = alSndpAllocate(g_pSoundEffectsPlayer,
                                      g_pSoundEffectInstrument->sounds[pending->sample])) >= 0) {
            *available = *pending;
            available->state = SOUND_EFFECT_SLOT_PLAYING;
            available->soundId = soundId;
            if (available->callback) {
                available->callback(SOUND_EFFECT_CALLBACK_START,
                                    available,
                                    available->userData1,
                                    available->userData2);
            }
            changes[freeIndex] = SOUND_EFFECT_CHANGE_ALL;
        } else if (pending->callback) {
            pending->callback(
                SOUND_EFFECT_CALLBACK_RELEASE, pending, pending->userData1, pending->userData2);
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
                if (__builtin_fabs(pitch - slot->pitchMultiplier) >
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
                            volume + MIN(slot->volumeFixed16 - volume, SOUND_EFFECT_VOLUME_STEP);
                    } else {
                        slot->volumeFixed16 =
                            volume - MIN(volume - slot->volumeFixed16, SOUND_EFFECT_VOLUME_STEP);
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
        changed = changes[index];
        if (slot->state != SOUND_EFFECT_SLOT_PLAYING || !changed) {
            continue;
        }
        alSndpSetSound(g_pSoundEffectsPlayer, slot->soundId);
        if (changed & SOUND_EFFECT_CHANGE_PITCH) {
            f32 outputPitch = slot->pitchMultiplier * g_awSoundEffectSampleRates[slot->sample] *
                              SOUND_EFFECT_SAMPLE_RATE_SCALE;
            alSndpSetPitch(
                g_pSoundEffectsPlayer,
                MAX(MIN(outputPitch, SOUND_EFFECT_PITCH_MAXIMUM), SOUND_EFFECT_PITCH_MINIMUM));
        }
        if (changed & SOUND_EFFECT_CHANGE_VOLUME) {
            if (slot->sample == SOUND_EFFECT_MENU_NAVIGATE ||
                slot->sample == SOUND_EFFECT_MENU_ACCEPT) {
                alSndpSetVol(
                    g_pSoundEffectsPlayer,
                    MAX(MIN((slot->volumeFixed16 * SOUND_EFFECT_VOLUME_GAIN) *
                                g_nConfiguredSoundEffectVolume * SOUND_EFFECT_VOLUME_CONVERSION,
                            SOUND_EFFECT_VOLUME_MAXIMUM),
                        0.0));
            } else {
                alSndpSetVol(
                    g_pSoundEffectsPlayer,
                    MAX(MIN((slot->volumeFixed16 * SOUND_EFFECT_VOLUME_GAIN) *
                                g_nGeneralSoundEffectVolumeScale * SOUND_EFFECT_VOLUME_CONVERSION,
                            SOUND_EFFECT_VOLUME_MAXIMUM),
                        0.0));
            }
        }
        if (changed & SOUND_EFFECT_CHANGE_PAN) {
            alSndpSetPan(g_pSoundEffectsPlayer,
                         MAX(MIN(slot->pan, SOUND_EFFECT_CONTROL_MAXIMUM), 0));
        }
        if (changed & SOUND_EFFECT_CHANGE_MIX) {
            alSndpSetFXMix(g_pSoundEffectsPlayer,
                           MAX(MIN(slot->effectsMix, SOUND_EFFECT_CONTROL_MAXIMUM), 0));
        }
        if (changed & SOUND_EFFECT_CHANGE_PRIORITY) {
            alSndpSetPriority(g_pSoundEffectsPlayer,
                              slot->soundId,
                              MAX(MIN(slot->priority, SOUND_EFFECT_CONTROL_MAXIMUM), 0));
        }
        if (changed & SOUND_EFFECT_CHANGE_PLAY) {
            alSndpPlay(g_pSoundEffectsPlayer);
        }
    }
    g_nStopAllSoundEffects = 0;
}
