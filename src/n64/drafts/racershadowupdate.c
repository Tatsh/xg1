#include "n64/drafts/racershadow.h"

void UpdateRacerShadowTracking(RacerProjectedShadow *object, SceneObject *previous) {
    RacerPhysicsStateCandidate *racer;

    racer = object->racer;
    if (!object->enabled) {
        object->position = *(RacerShadowVector *)racer->chassisEndpoints[1];
        if (g_nRaceLocalPlayerCount < RACER_SHADOW_TRACKING_PLAYER_LIMIT) {
            object->remainingDelayTicks--;
            if (object->remainingDelayTicks == 0) {
                object->enabled = 1;
            }
        }
    } else {
        object->position = *(RacerShadowVector *)racer->chassisEndpoints[1];
    }
}
