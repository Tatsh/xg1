#include "n64/audio/spatialsound.h"
#include "n64/weapon/weaponcontrols.h"

s32 CalculateRacerSpatialSoundParameters(
    RacerPhysicsStateCandidate *racer, f32 *pitch, s32 *volume, s32 *pan, s32 *effectsMix) {
    return CalculateSpatialSoundParameters(racer->position[0],
                                           racer->position[1],
                                           racer->position[2],
                                           racer->frameDisplacement[0],
                                           racer->frameDisplacement[1],
                                           racer->frameDisplacement[2],
                                           pitch,
                                           volume,
                                           pan,
                                           effectsMix,
                                           racer->finishState ? SPATIAL_SOUND_NEAREST_LISTENER :
                                                                racer->soundRacerIndex);
}
