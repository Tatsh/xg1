#include "n64/drafts/swaypropupdate.h"

#include "common/libultra/include/math.h"
#include "n64/drafts/racerphysics.h"

enum { SWAY_PROP_REFRESH_PHASE_MASK = 7 };

void UpdateSwayingTrackProp(SwayingTrackPropCandidate *object, SceneObject *previous) {
    f32 delta[3];
    f32 distance, nearestDistance;
    f32 x, y, z;
    s32 i, nearest;

    if (!object->swayEnabled && (g_nSimulationTick & SWAY_PROP_REFRESH_PHASE_MASK) ==
                                    (object->phase & SWAY_PROP_REFRESH_PHASE_MASK)) {
        nearest = -1;
        nearestDistance = g_flSwayPropSearchDistanceSquared;
        for (i = 0; i < g_nCollisionRacerLimit; i++) {
            x = g_adRacerPhysicsStates[i].position[0] - object->renderable.position[0];
            y = g_adRacerPhysicsStates[i].position[1] - object->renderable.position[1];
            z = g_adRacerPhysicsStates[i].position[2] - object->renderable.position[2];
            distance = x * x + y * y + z * z;
            if (distance < nearestDistance) {
                nearestDistance = distance;
                nearest = i;
            }
        }
        if (nearest >= 0) {
            object->nearestRacer = (RacerState *)&g_adRacerPhysicsStates[nearest];
        } else {
            object->nearestRacer = 0;
        }
    }
    if (object->nearestRacer) {
        delta[0] = object->nearestRacer->position[0] - object->renderable.position[0];
        delta[1] = object->nearestRacer->position[1] - object->renderable.position[1];
        delta[2] = object->nearestRacer->position[2] - object->renderable.position[2];
        distance = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
        if (distance < g_flSwayPropRepulsionDistanceSquared) {
            distance = __builtin_sqrtf(distance);
            delta[0] /= distance;
            delta[1] /= distance;
            delta[2] /= distance;
            object->deflection[0] *= g_dSwayPropProximityRetention;
            object->deflection[1] *= g_dSwayPropProximityRetention;
            object->deflection[2] *= g_dSwayPropProximityRetention;
            distance = g_flSwayPropRepulsionRadius - distance;
            object->deflection[0] -= (delta[0] * distance) * g_dSwayPropRepulsionScale;
            object->deflection[1] -= (delta[1] * distance) * g_dSwayPropRepulsionScale;
            object->deflection[2] -= (delta[2] * distance) * g_dSwayPropRepulsionScale;
        }
    }
    object->deflection[0] *= g_dSwayPropDeflectionRetention;
    object->deflection[1] *= g_dSwayPropDeflectionRetention;
    object->deflection[2] *= g_dSwayPropDeflectionRetention;
    object->axialOffset = sinf((f32)g_nSimulationTick * g_dSwayPropAxialPhaseRate + object->phase) *
                          g_flSwayPropAxialAmplitude;
    if (object->flare) {
        ((RenderableSceneObjectCandidate *)object->flare)->position[0] =
            object->renderable.position[0] + object->axis[0] * object->axialOffset;
        ((RenderableSceneObjectCandidate *)object->flare)->position[1] =
            object->renderable.position[1] + object->axis[1] * object->axialOffset;
        ((RenderableSceneObjectCandidate *)object->flare)->position[2] =
            object->renderable.position[2] + object->axis[2] * object->axialOffset;
    }
    if (object->billboard) {
        ((RenderableSceneObjectCandidate *)object->billboard)->position[0] =
            object->renderable.position[0] +
            object->axis[0] * (object->axialOffset - g_flSwayPropBillboardOffset);
        ((RenderableSceneObjectCandidate *)object->billboard)->position[1] =
            object->renderable.position[1] +
            object->axis[1] * (object->axialOffset - g_flSwayPropBillboardOffset);
        ((RenderableSceneObjectCandidate *)object->billboard)->position[2] =
            object->renderable.position[2] +
            object->axis[2] * (object->axialOffset - g_flSwayPropBillboardOffset);
    }
}
