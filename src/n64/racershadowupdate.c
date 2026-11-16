#include "n64/drafts/racershadow.h"

void UpdateRacerShadowTracking(SceneObject *object, SceneObject *previous) {
    RacerProjectedShadow *shadow = (RacerProjectedShadow *)object;
    RacerPhysicsStateCandidate *racer;

    racer = shadow->racer;
    if (!shadow->enabled) {
        shadow->position = *(RacerShadowVector *)racer->chassisEndpoints[1];
        if (g_nRaceLocalPlayerCount < RACER_SHADOW_TRACKING_PLAYER_LIMIT) {
            shadow->remainingDelayTicks--;
            if (shadow->remainingDelayTicks == 0) {
                shadow->enabled = 1;
            }
        }
    } else {
        shadow->position = *(RacerShadowVector *)racer->chassisEndpoints[1];
    }
}
