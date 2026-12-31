#include "n64/race/racerdetach.h"

#include "n64/weapon/chaseformation.h"

#define RACER_DETACH_DISPLACEMENT 600000.0f

enum { RACER_DETACH_NO_CONTACT = -1, RACER_DETACH_OPAQUE = 255, RACER_DETACH_MOTION_ENABLED = 1 };

typedef struct {
    f32 values[3];
} RacerDetachVector;

void OffsetRacerAwayFromTrackSurface(RacerPhysicsStateCandidate *racer) {
    RacerDetachVector normal;

    normal = *(RacerDetachVector *)racer->trackProbe.path.sampleUpVectors[0];
    NormalizeVectorComponentsUnchecked(&normal.values[0], &normal.values[1], &normal.values[2]);
    racer->controlMode = CHASE_RACER_DETACHED;
    racer->chassisEndpoints[1][0] -= normal.values[0] * RACER_DETACH_DISPLACEMENT;
    racer->chassisEndpoints[1][1] -= normal.values[1] * RACER_DETACH_DISPLACEMENT;
    racer->chassisEndpoints[1][2] -= normal.values[2] * RACER_DETACH_DISPLACEMENT;
    racer->chassisEndpoints[0][0] -= normal.values[0] * RACER_DETACH_DISPLACEMENT;
    racer->chassisEndpoints[0][1] -= normal.values[1] * RACER_DETACH_DISPLACEMENT;
    racer->chassisEndpoints[0][2] -= normal.values[2] * RACER_DETACH_DISPLACEMENT;
    racer->chassisEndpoints[0][0] -= normal.values[0] * RACER_DETACH_DISPLACEMENT;
    racer->chassisEndpoints[0][1] -= normal.values[1] * RACER_DETACH_DISPLACEMENT;
    racer->chassisEndpoints[0][2] -= normal.values[2] * RACER_DETACH_DISPLACEMENT;
    racer->secondaryChassisPoints[1][0] -= normal.values[0] * RACER_DETACH_DISPLACEMENT;
    racer->secondaryChassisPoints[1][1] -= normal.values[1] * RACER_DETACH_DISPLACEMENT;
    racer->secondaryChassisPoints[1][2] -= normal.values[2] * RACER_DETACH_DISPLACEMENT;
    racer->secondaryChassisPoints[0][0] -= normal.values[0] * RACER_DETACH_DISPLACEMENT;
    racer->secondaryChassisPoints[0][1] -= normal.values[1] * RACER_DETACH_DISPLACEMENT;
    racer->secondaryChassisPoints[0][2] -= normal.values[2] * RACER_DETACH_DISPLACEMENT;
    racer->position[0] -= normal.values[0] * RACER_DETACH_DISPLACEMENT;
    racer->position[1] -= normal.values[1] * RACER_DETACH_DISPLACEMENT;
    racer->position[2] -= normal.values[2] * RACER_DETACH_DISPLACEMENT;
    racer->rearTrackContact.kind = RACER_DETACH_NO_CONTACT;
    racer->frontTrackContact.kind = RACER_DETACH_NO_CONTACT;
    racer->transparency = RACER_DETACH_OPAQUE;
    racer->finishMotionFlag = RACER_DETACH_MOTION_ENABLED;
}
