#include "n64/effect/trackflashupdate.h"

#include "common/random.h"
#include "n64/audio/sound.h"
#include "n64/audio/spatialsound.h"

enum {
    TRACK_FLASH_DECAY_RANGE = 32,
    TRACK_FLASH_MINIMUM_DECAY = 8,
    TRACK_FLASH_ORIENTATION_RANGE = 2,
    TRACK_FLASH_VISIBILITY_GRACE = 3,
    TRACK_FLASH_IDLE_PERIOD = 300,
    TRACK_FLASH_SEQUENCE_RANGE = 256,
    TRACK_FLASH_SINGLE_LIMIT = 16,
    TRACK_FLASH_DOUBLE_LIMIT = 64,
    TRACK_FLASH_TRIPLE_LIMIT = 128,
    TRACK_FLASH_QUADRUPLE_LIMIT = 144,
    TRACK_FLASH_SEQUENCE_SOUND = 48,
    TRACK_FLASH_SOUND_VOLUME = 0x10000,
    TRACK_FLASH_SOUND_PAN = 64
};

void UpdateIntermittentTrackFlash(IntermittentTrackFlash *object, SceneObject *previous) {
    s32 choice;
    s32 i;

    if (object->remainingPulses > 0) {
        object->opacity -= object->decayStep;
        if (object->opacity <= 0) {
            object->remainingPulses--;
            if (object->remainingPulses > 0) {
                object->opacity = TRACK_FLASH_COLOR_MAXIMUM;
                object->decayStep =
                    GenerateBoundedGameRandom(TRACK_FLASH_DECAY_RANGE) + TRACK_FLASH_MINIMUM_DECAY;
                object->reverseFacing = GenerateBoundedGameRandom(TRACK_FLASH_ORIENTATION_RANGE);
                object->halfWidth = GenerateBoundedGameRandom(TRACK_FLASH_ORIENTATION_RANGE);
            } else {
                object->opacity = 0;
                object->lastSequenceTick = g_nSimulationTick;
            }
        }
    } else if (object->lastVisibleTick >= g_nSimulationTick - TRACK_FLASH_VISIBILITY_GRACE) {
        if (object->lastSequenceTick < g_nSimulationTick - TRACK_FLASH_IDLE_PERIOD) {
            choice = GenerateBoundedGameRandom(TRACK_FLASH_SEQUENCE_RANGE);
            if (choice < TRACK_FLASH_SINGLE_LIMIT) {
                object->remainingPulses = 1;
            } else if (choice < TRACK_FLASH_DOUBLE_LIMIT) {
                object->remainingPulses = 2;
            } else if (choice < TRACK_FLASH_TRIPLE_LIMIT) {
                object->remainingPulses = 3;
            } else if (choice < TRACK_FLASH_QUADRUPLE_LIMIT) {
                object->remainingPulses = 4;
            } else {
                object->remainingPulses = 0;
            }
            if (object->remainingPulses > 0) {
                object->opacity = TRACK_FLASH_COLOR_MAXIMUM;
                object->decayStep =
                    GenerateBoundedGameRandom(TRACK_FLASH_DECAY_RANGE) + TRACK_FLASH_MINIMUM_DECAY;
                object->reverseFacing = GenerateBoundedGameRandom(TRACK_FLASH_ORIENTATION_RANGE);
                object->halfWidth = GenerateBoundedGameRandom(TRACK_FLASH_ORIENTATION_RANGE);
                QueueSoundEffectWithControls(TRACK_FLASH_SEQUENCE_SOUND,
                                             1.0f,
                                             TRACK_FLASH_SOUND_VOLUME,
                                             TRACK_FLASH_SOUND_PAN,
                                             0);
            }
        }
        object->lastSequenceTick = g_nSimulationTick;
    }
    for (i = 0; i < g_nActiveRaceViewportCount; i++) {
        if (g_adRaceViewportCameras[i].trackedFlashIdentifier == object->identifier) {
            g_adRaceViewportCameras[i].fogWhiteness = object->opacity;
        }
    }
}
