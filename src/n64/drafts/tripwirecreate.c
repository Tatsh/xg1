#include "n64/tripwirecreate.h"

#include "common/random.h"
#include "n64/drafts/visiblescene.h"
#include "n64/lighting.h"
#include "n64/recoveryportal.h"

enum {
    TRIPWIRE_CREATE_POOL_KIND = 1,
    TRIPWIRE_CREATE_ARMED_TICKS = 1000,
    TRIPWIRE_CREATE_ANGLE_STEP_MINIMUM = 512,
    TRIPWIRE_CREATE_ANGLE_STEP_VARIANTS = 90,
    TRIPWIRE_CREATE_NO_BUFFER = -1
};

#define TRIPWIRE_CREATE_BEAM_RADIUS 10.0f
#define TRIPWIRE_CREATE_ENDPOINT_SCALE 0.78f

void CreateTrackTripwireTrap(RacerPhysicsStateCandidate *racer, f32 position[3]) {
    TrackTripwireTrap *object;

    object = AllocateCombatEffectSlot(TRIPWIRE_CREATE_POOL_KIND);
    if (!object) {
        return;
    }
    object->flags = VISIBLE_SCENE_DEFERRED | VISIBLE_SCENE_IGNORE_FACING;
    object->update = UpdateTrackTripwireTrap;
    object->render = RenderTrackTripwireTrap;
    object->position.values[0] = position[0];
    object->position.values[1] = position[1];
    object->position.values[2] = position[2];
    object->previousPosition.values[0] = position[0];
    object->previousPosition.values[1] = position[1];
    object->previousPosition.values[2] = position[2];
    InitializePairedLightSets(&object->lighting);
    object->velocity.values[0] = racer->gravity.acceleration[0];
    object->velocity.values[1] = racer->gravity.acceleration[1];
    object->velocity.values[2] = racer->gravity.acceleration[2];
    object->gravityAcceleration.values[0] = racer->gravity.acceleration[0];
    object->gravityAcceleration.values[1] = racer->gravity.acceleration[1];
    object->gravityAcceleration.values[2] = racer->gravity.acceleration[2];
    object->phase = TRIPWIRE_TRAVELLING;
    object->path = racer->trackProbe.path;
    object->forwardDirection.values[0] =
        object->path.sampleDirections[object->path.activeSample][0];
    object->forwardDirection.values[1] =
        object->path.sampleDirections[object->path.activeSample][1];
    object->forwardDirection.values[2] =
        object->path.sampleDirections[object->path.activeSample][2];
    object->remainingArmedTicks = TRIPWIRE_CREATE_ARMED_TICKS;
    object->endpointAngles[0] = 0;
    object->endpointAngles[1] = 0;
    object->beamRadius = TRIPWIRE_CREATE_BEAM_RADIUS;
    object->endpointAngleSteps[0] = GenerateBoundedGameRandom(TRIPWIRE_CREATE_ANGLE_STEP_VARIANTS) +
                                    TRIPWIRE_CREATE_ANGLE_STEP_MINIMUM;
    object->endpointAngleSteps[1] = GenerateBoundedGameRandom(TRIPWIRE_CREATE_ANGLE_STEP_VARIANTS) +
                                    TRIPWIRE_CREATE_ANGLE_STEP_MINIMUM;
    object->cachedBeamVertices = 0;
    object->cachedBeamBufferIndex = TRIPWIRE_CREATE_NO_BUFFER;
    object->endpointScale = TRIPWIRE_CREATE_ENDPOINT_SCALE;
    object->soundHandle = TRIPWIRE_NO_SOUND;
}
