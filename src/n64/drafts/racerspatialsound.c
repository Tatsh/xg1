#include "n64/drafts/racerphysics.h"
#include "n64/sound.h"
#include "n64/spatialsound.h"

enum {
    RACER_SPATIAL_SOUND_DEFAULT_PAN = 64,
    RACER_SPATIAL_SOUND_DEFAULT_EFFECTS_MIX = 0,
    RACER_SPATIAL_SOUND_ALL_LISTENERS = -1
};

#define RACER_SPATIAL_SOUND_DEFAULT_PITCH 1.0f

void PlayRacerSpatialSoundWithParameters(RacerPhysicsStateCandidate *racer, s32 sample, s32 value) {
    f32 pitch;
    s32 volume;
    s32 pan;
    s32 effectsMix;
    s32 listenerIndex;
    f32 x;
    f32 y;
    f32 z;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;

    listenerIndex = racer->finishState ? RACER_SPATIAL_SOUND_ALL_LISTENERS : racer->soundRacerIndex;
    x = racer->position[0];
    y = racer->position[1];
    z = racer->position[2];
    velocityX = racer->frameDisplacement[0];
    velocityY = racer->frameDisplacement[1];
    velocityZ = racer->frameDisplacement[2];
    pitch = RACER_SPATIAL_SOUND_DEFAULT_PITCH;
    volume = value;
    pan = RACER_SPATIAL_SOUND_DEFAULT_PAN;
    effectsMix = RACER_SPATIAL_SOUND_DEFAULT_EFFECTS_MIX;
    if (CalculateSpatialSoundParameters(x,
                                        y,
                                        z,
                                        velocityX,
                                        velocityY,
                                        velocityZ,
                                        &pitch,
                                        &volume,
                                        &pan,
                                        &effectsMix,
                                        listenerIndex)) {
        QueueSoundEffectWithControls(sample, pitch, volume, pan, effectsMix);
    }
}
