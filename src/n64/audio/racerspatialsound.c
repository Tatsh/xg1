#include "n64/audio/sound.h"
#include "n64/audio/spatialsound.h"
#include "n64/race/racerphysics.h"

void PlayRacerSpatialSound(RacerPhysicsStateCandidate *racer, s32 sample) {
    s32 listenerIndex;
    f32 x;
    f32 y;
    f32 z;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;

    listenerIndex = racer->finishState ? SPATIAL_SOUND_NEAREST_LISTENER : racer->soundRacerIndex;
    x = racer->position[0];
    y = racer->position[1];
    z = racer->position[2];
    velocityX = racer->frameDisplacement[0];
    velocityY = racer->frameDisplacement[1];
    velocityZ = racer->frameDisplacement[2];
    PlaySpatialSoundWithParameters(x,
                                   y,
                                   z,
                                   velocityX,
                                   velocityY,
                                   velocityZ,
                                   sample,
                                   listenerIndex,
                                   SOUND_VOLUME_UNITY_FIXED16);
}
