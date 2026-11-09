#include "n64/drafts/enginecallback.h"

#include "n64/drafts/followcamera.h"

s32 HandleRacerEngineSound(s32 event, SoundEffectSlot *slot, u32 userData1, u32 userData2) {
    AudioRacerSnapshot *racer = &g_adAudioRacerSnapshots[userData2][g_nAudioSnapshotBank];
    s32 volume;
    s32 difference;

    switch ((u32)event) {
    case SOUND_EFFECT_CALLBACK_START:
        slot->pan = ENGINE_SOUND_CENTER_PAN;
        slot->volumeFixed16 = 0;
        slot->effectsMix = 0;
        slot->priority = ENGINE_SOUND_PRIORITY;
        slot->pitchMultiplier = g_flEngineSoundInitialPitch;
        break;
    case SOUND_EFFECT_CALLBACK_RELEASE:
        g_anRacerEngineSoundRequested[userData2] = 0;
        break;
    case SOUND_EFFECT_CALLBACK_UPDATE:
        if (!g_anRacerEngineSoundEnabled[userData2]) {
            slot->volumeFixed16 = slot->volumeFixed16 < ENGINE_SOUND_VOLUME_STEP ?
                                      0 :
                                      slot->volumeFixed16 - ENGINE_SOUND_VOLUME_STEP;
        } else {
            volume = SPATIAL_SOUND_MAX(
                SPATIAL_SOUND_MIN(racer->forwardSpeed * g_flEngineSoundVolumeScale,
                                  g_flEngineSoundVolumeMaximum),
                0.0f);
            slot->pitchMultiplier =
                SPATIAL_SOUND_MIN(racer->forwardSpeed * g_dEngineSoundPitchScale,
                                  g_dEngineSoundPitchMaximum) <= g_dEngineSoundPitchOffset ?
                    g_flEngineSoundPitchMinimum :
                    SPATIAL_SOUND_MIN(racer->forwardSpeed * g_dEngineSoundPitchScale,
                                      g_dEngineSoundPitchMaximum) +
                        g_dEngineSoundPitchOffset;
            slot->pan = ENGINE_SOUND_CENTER_PAN;
            slot->effectsMix = 0;
            if (userData2 < (u32)g_nActiveRaceViewportCount &&
                racer->cameraMode == CAMERA_FIRST_PERSON_MODE) {
                volume = volume * ENGINE_SOUND_FIRST_PERSON_NUMERATOR /
                         ENGINE_SOUND_FIRST_PERSON_DENOMINATOR;
            }
            CalculateSpatialSoundParameters(racer->position[0],
                                            racer->position[1],
                                            racer->position[2],
                                            racer->displacement[0],
                                            racer->displacement[1],
                                            racer->displacement[2],
                                            &slot->pitchMultiplier,
                                            &volume,
                                            &slot->pan,
                                            &slot->effectsMix,
                                            g_anRacerSoundListeners[userData2]);
            if (slot->volumeFixed16 >= volume) {
                slot->volumeFixed16 = volume;
            } else {
                difference = volume - slot->volumeFixed16;
                slot->volumeFixed16 = difference < ENGINE_SOUND_VOLUME_STEP ?
                                          slot->volumeFixed16 + difference :
                                          slot->volumeFixed16 + ENGINE_SOUND_VOLUME_STEP;
            }
        }
        if (slot->volumeFixed16 <= 0 && userData2 >= (u32)g_nActiveRaceViewportCount) {
            g_anRacerEngineSoundEnabled[userData2] = 0;
            return -1;
        }
        break;
    }
    return 0;
}
