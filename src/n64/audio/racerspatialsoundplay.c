#include "n64/audio/sound.h"
#include "n64/audio/spatialsound.h"
#include "n64/race/racerphysics.h"

#define XG1_SPATIAL_SOUND_PLAY_DEFINITION extern __inline__
#include "n64/audio/spatialsoundplay.c"
#undef XG1_SPATIAL_SOUND_PLAY_DEFINITION

void PlayRacerSpatialSoundWithParameters(RacerPhysicsStateCandidate *racer, s32 sample, s32 value) {
    PlaySpatialSoundWithParameters(racer->position[0],
                                   racer->position[1],
                                   racer->position[2],
                                   racer->frameDisplacement[0],
                                   racer->frameDisplacement[1],
                                   racer->frameDisplacement[2],
                                   sample,
                                   racer->finishState ? SPATIAL_SOUND_NEAREST_LISTENER :
                                                        racer->soundRacerIndex,
                                   value);
}
