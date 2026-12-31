#include "n64/audio/windcallback.h"

s32 HandleRacerWindSound(s32 event, SoundEffectSlot *slot, u32 userData1, u32 userData2) {
    AudioRacerSnapshot *racer = &g_adAudioRacerSnapshots[userData2][g_nAudioSnapshotBank];
    f32 speed, pitch;
    s32 volume;

    switch ((u32)event) {
    case SOUND_EFFECT_CALLBACK_START:
        slot->pan = WIND_SOUND_CENTER_PAN;
        slot->volumeFixed16 = 0;
        slot->effectsMix = 0;
        slot->priority = WIND_SOUND_PRIORITY;
        slot->pitchMultiplier = g_flWindSoundInitialPitch;
        break;
    case SOUND_EFFECT_CALLBACK_RELEASE:
        g_anRacerWindSoundRequested[userData2] = 0;
        /* Release also applies the final control update. */
    case SOUND_EFFECT_CALLBACK_UPDATE:
        if (racer->frontContactFrames >= WIND_SOUND_MINIMUM_CONTACT_FRAMES) {
            speed = __builtin_sqrtf(racer->displacement.values[0] * racer->displacement.values[0] +
                                    racer->displacement.values[1] * racer->displacement.values[1] +
                                    racer->displacement.values[2] * racer->displacement.values[2]);
            switch (racer->frontContactKind) {
            case WIND_SOUND_NORMAL_RESPONSE_CONTACT:
                pitch = SPATIAL_SOUND_MIN(speed * g_dWindSoundNormalPitchScale,
                                          g_dWindSoundNormalPitchMaximum) <= 0.0 ?
                            g_flWindSoundNormalPitchMinimum :
                            SPATIAL_SOUND_MIN(speed * g_dWindSoundNormalPitchScale,
                                              g_dWindSoundNormalPitchMaximum) +
                                g_dWindSoundNormalPitchOffset;
                volume = SPATIAL_SOUND_MAX(SPATIAL_SOUND_MIN(speed * g_dWindSoundNormalVolumeScale,
                                                             g_dWindSoundVolumeMaximum),
                                           0.0);
                break;
            case WIND_SOUND_EARLY_SATURATION_CONTACT:
            case TRACK_COLLISION_VELOCITY_CONTACT:
                pitch = SPATIAL_SOUND_MIN(speed * g_dWindSoundEarlyPitchScale,
                                          g_dWindSoundEarlyPitchMaximum) <= 0.0 ?
                            g_flWindSoundEarlyPitchMinimum :
                            SPATIAL_SOUND_MIN(speed * g_dWindSoundEarlyPitchScale,
                                              g_dWindSoundEarlyPitchMaximum) +
                                g_dWindSoundEarlyPitchOffset;
                volume = SPATIAL_SOUND_MAX(SPATIAL_SOUND_MIN(speed * g_dWindSoundEarlyVolumeScale,
                                                             g_dWindSoundVolumeMaximum),
                                           0.0);
                break;
            default:
                pitch = slot->pitchMultiplier;
                volume = 0;
                break;
            }
        } else {
            pitch = slot->pitchMultiplier;
            volume = 0;
        }
        if (racer->cameraMode == CAMERA_FIRST_PERSON_MODE) {
            volume =
                volume * WIND_SOUND_FIRST_PERSON_NUMERATOR / WIND_SOUND_FIRST_PERSON_DENOMINATOR;
        }
        slot->pitchMultiplier = (slot->pitchMultiplier * g_flWindSoundPitchHistoryWeight + pitch) *
                                g_flWindSoundPitchResponseScale;
        slot->volumeFixed16 = (slot->volumeFixed16 * WIND_SOUND_HISTORY_WEIGHT + volume) /
                              WIND_SOUND_RESPONSE_DIVISOR;
        slot->pan =
            g_abAudioListenerPanOffsets[g_nSplitScreenLayout][userData2] + WIND_SOUND_CENTER_PAN;
        slot->effectsMix = 0;
        break;
    }
    return 0;
}
