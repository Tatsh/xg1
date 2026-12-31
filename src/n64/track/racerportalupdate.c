#include "n64/race/racerphysics.h"
#include "n64/track/recoveryportal.h"

#define RACER_PORTAL_PREDICTION_FRAMES(state) ((state)->path.sampleSideOffsets[0])
#define RACER_PORTAL_PREDICTION_DECREMENT 1.0f

typedef struct {
    f32 components[3];
} PortalPredictionVector;

void UpdateRacerPortalEndpoint(RacerPortalEndpointPrefix *endpoint, void *previous) {
    RacerPortalEndpointPrefix *view = endpoint;
    PortalTransitState *paired = endpoint->transit.paired;
    RacerPhysicsStateCandidate *racer = endpoint->transit.racer;
    PortalPredictionVector position;
    PortalPredictionVector velocity;
    s32 step;

    if (endpoint->transit.kind == PORTAL_RECOVERY_SOURCE &&
        endpoint->transit.phase != PORTAL_CLOSING) {
        if (RACER_PORTAL_PREDICTION_FRAMES(&endpoint->transit) >= 0.0f) {
            position = *(PortalPredictionVector *)racer->chassisEndpoints[0];
            velocity = *(PortalPredictionVector *)racer->velocity;
            for (step = 0; (f32)step < RACER_PORTAL_PREDICTION_FRAMES(&endpoint->transit); step++) {
                position.components[0] += velocity.components[0];
                position.components[1] += velocity.components[1];
                position.components[2] += velocity.components[2];
                velocity.components[0] += racer->gravity.acceleration[0];
                velocity.components[1] += racer->gravity.acceleration[1];
                velocity.components[2] += racer->gravity.acceleration[2];
            }
            *(PortalPredictionVector *)endpoint->transit.path.samplePositions[0] = position;
            *(PortalPredictionVector *)view->position = position;
            RACER_PORTAL_PREDICTION_FRAMES(&endpoint->transit) -= RACER_PORTAL_PREDICTION_DECREMENT;
        } else {
            endpoint->transit.path.samplePositions[0][0] = racer->position[0];
            endpoint->transit.path.samplePositions[0][1] = racer->position[1];
            endpoint->transit.path.samplePositions[0][2] = racer->position[2];
            view->position[0] = racer->position[0];
            view->position[1] = racer->position[1];
            view->position[2] = racer->position[2];
        }
    }
    if (endpoint->transit.phase == PORTAL_DORMANT) {
        view->position[0] =
            racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][0];
        view->position[1] =
            racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][1];
        view->position[2] =
            racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][2];
    }
    UpdatePortalTransitState(&endpoint->transit, paired, view->position);
}
