#include "n64/audio/enginecallback.h"

#include "n64/race/followcamera.h"

s32 HandleRacerEngineSound(s32 event, SoundEffectSlot *slot, u32 userData1, u32 userData2) {
    AudioRacerSnapshot *racer = &g_adAudioRacerSnapshots[userData2][g_nAudioSnapshotBank];
    s32 volume;

    switch ((u32)event) {
    case SOUND_EFFECT_CALLBACK_START:
        slot->pan = ENGINE_SOUND_CENTER_PAN;
        slot->volumeFixed16 = 0;
        slot->effectsMix = 0;
        slot->priority = ENGINE_SOUND_PRIORITY;
        slot->pitchMultiplier = ENGINE_SOUND_INITIAL_PITCH;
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
            volume =
                SPATIAL_SOUND_MAX(SPATIAL_SOUND_MIN(racer->forwardSpeed * ENGINE_SOUND_VOLUME_SCALE,
                                                    ENGINE_SOUND_VOLUME_MAXIMUM),
                                  0.0f);
            slot->pitchMultiplier =
                SPATIAL_SOUND_MIN(racer->forwardSpeed * ENGINE_SOUND_PITCH_SCALE,
                                  ENGINE_SOUND_PITCH_MAXIMUM) <= ENGINE_SOUND_PITCH_OFFSET ?
                    ENGINE_SOUND_PITCH_MINIMUM :
                    SPATIAL_SOUND_MIN(racer->forwardSpeed * ENGINE_SOUND_PITCH_SCALE,
                                      ENGINE_SOUND_PITCH_MAXIMUM) +
                        ENGINE_SOUND_PITCH_OFFSET;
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
                                            racer->displacement.values[0],
                                            racer->displacement.values[1],
                                            racer->displacement.values[2],
                                            &slot->pitchMultiplier,
                                            &volume,
                                            &slot->pan,
                                            &slot->effectsMix,
                                            g_anRacerSoundListeners[userData2]);
            if (slot->volumeFixed16 >= volume) {
                slot->volumeFixed16 = volume;
            } else {
                slot->volumeFixed16 = (volume - slot->volumeFixed16) < ENGINE_SOUND_VOLUME_STEP ?
                                          slot->volumeFixed16 + (volume - slot->volumeFixed16) :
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
