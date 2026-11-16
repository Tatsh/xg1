#include "tripwire.h"

/* @stub Exact instruction matching and control storage remain unfinished. */
void UpdateTrackTripwireTrap(TrackTripwireTrap *object, void *previous) {
    RacerMovementContactCandidate contact;
    f32 explosionDirection[4];
    TripwireVector direction;
    TripwireVector relative;
    s32 endpointsTooFar;
    s32 checkTripwire;
    s32 detonate;
    s32 i;
    f32 length;
    f32 projection;

    (void)previous;
    endpointsTooFar = 0;
    checkTripwire = 0;
    detonate = 0;
    switch (object->phase) {
    case TRIPWIRE_TRAVELLING:
        object->previousPosition = object->position;
        object->position.values[0] += object->velocity.values[0];
        object->position.values[1] += object->velocity.values[1];
        object->position.values[2] += object->velocity.values[2];
        RunActiveTrackMovementProbe(object->previousPosition.values,
                                    object->position.values,
                                    TRIPWIRE_PROBE_RADIUS,
                                    &contact);
        object->velocity.values[0] += object->gravityAcceleration.values[0] * 2;
        object->velocity.values[1] += object->gravityAcceleration.values[1] * 2;
        object->velocity.values[2] += object->gravityAcceleration.values[2] * 2;
        if (contact.velocityCorrection[0] != 0.0 || contact.velocityCorrection[1] != 0.0 ||
            contact.velocityCorrection[2] != 0.0) {
            if (contact.kind != TRIPWIRE_NO_CONTACT) {
                object->phase = TRIPWIRE_EXTENDING;
                object->endpointVelocities[0].values[0] =
                    object->path.sampleLateralDirections[object->path.activeSample][0] *
                    TRIPWIRE_NEGATIVE_SPREAD_SPEED;
                object->endpointVelocities[0].values[1] =
                    object->path.sampleLateralDirections[object->path.activeSample][1] *
                    TRIPWIRE_NEGATIVE_SPREAD_SPEED;
                object->endpointVelocities[0].values[2] =
                    object->path.sampleLateralDirections[object->path.activeSample][2] *
                    TRIPWIRE_NEGATIVE_SPREAD_SPEED;
                object->endpointVelocities[1].values[0] =
                    object->path.sampleLateralDirections[object->path.activeSample][0] *
                    TRIPWIRE_POSITIVE_SPREAD_SPEED;
                object->endpointVelocities[1].values[1] =
                    object->path.sampleLateralDirections[object->path.activeSample][1] *
                    TRIPWIRE_POSITIVE_SPREAD_SPEED;
                object->endpointVelocities[1].values[2] =
                    object->path.sampleLateralDirections[object->path.activeSample][2] *
                    TRIPWIRE_POSITIVE_SPREAD_SPEED;
                object->endpointMoving[0] = 1;
                object->endpointMoving[1] = 1;
                object->unrecoveredContactState = 0;
            }
        } else {
            direction.values[0] = object->position.values[0] -
                                  object->path.samplePositions[object->path.activeSample][0];
            direction.values[1] = object->position.values[1] -
                                  object->path.samplePositions[object->path.activeSample][1];
            direction.values[2] = object->position.values[2] -
                                  object->path.samplePositions[object->path.activeSample][2];
            if (TRIPWIRE_LENGTH(direction) > TRIPWIRE_TRAVEL_LIMIT) {
                object->phase = TRIPWIRE_REMOVING;
                detonate = 1;
            }
        }
        object->endpointPositions[0] = object->position;
        object->endpointPositions[1] = object->position;
        break;
    case TRIPWIRE_EXTENDING:
        checkTripwire = 1;
        if (object->endpointScale < TRIPWIRE_ENDPOINT_SCALE_LIMIT) {
            object->endpointScale += TRIPWIRE_ENDPOINT_SCALE_STEP;
        }
        if (object->beamRadius < TRIPWIRE_BEAM_RADIUS_LIMIT) {
            object->beamRadius += TRIPWIRE_BEAM_RADIUS_STEP;
        }
        if (object->endpointMoving[0]) {
            direction = object->endpointPositions[0];
            object->endpointPositions[0].values[0] += object->endpointVelocities[0].values[0];
            object->endpointPositions[0].values[1] += object->endpointVelocities[0].values[1];
            object->endpointPositions[0].values[2] += object->endpointVelocities[0].values[2];
            RunActiveTrackMovementProbe(direction.values,
                                        object->endpointPositions[0].values,
                                        TRIPWIRE_PROBE_RADIUS,
                                        &contact);
            if (contact.kind > 0) {
                object->endpointMoving[0] = 0;
            }
            object->endpointVelocities[0].values[0] += contact.velocityCorrection[0];
            object->endpointVelocities[0].values[1] += contact.velocityCorrection[1];
            object->endpointVelocities[0].values[2] += contact.velocityCorrection[2];
            object->endpointVelocities[0].values[0] += object->gravityAcceleration.values[0];
            object->endpointVelocities[0].values[1] += object->gravityAcceleration.values[1];
            object->endpointVelocities[0].values[2] += object->gravityAcceleration.values[2];
            direction.values[0] = object->endpointPositions[0].values[0] -
                                  object->path.samplePositions[object->path.activeSample][0];
            direction.values[1] = object->endpointPositions[0].values[1] -
                                  object->path.samplePositions[object->path.activeSample][1];
            direction.values[2] = object->endpointPositions[0].values[2] -
                                  object->path.samplePositions[object->path.activeSample][2];
            if (TRIPWIRE_LENGTH(direction) > TRIPWIRE_ENDPOINT_TRAVEL_LIMIT) {
                endpointsTooFar = 1;
            }
        } else {
            object->endpointAngles[0] =
                (object->endpointAngles[0] + object->endpointAngleSteps[0]) & TRIPWIRE_ANGLE_MASK;
        }
        if (object->endpointMoving[1]) {
            direction = object->endpointPositions[1];
            object->endpointPositions[1].values[0] += object->endpointVelocities[1].values[0];
            object->endpointPositions[1].values[1] += object->endpointVelocities[1].values[1];
            object->endpointPositions[1].values[2] += object->endpointVelocities[1].values[2];
            RunActiveTrackMovementProbe(direction.values,
                                        object->endpointPositions[1].values,
                                        TRIPWIRE_PROBE_RADIUS,
                                        &contact);
            if (contact.kind > 0) {
                object->endpointMoving[1] = 0;
            }
            object->endpointVelocities[1].values[0] += contact.velocityCorrection[0];
            object->endpointVelocities[1].values[1] += contact.velocityCorrection[1];
            object->endpointVelocities[1].values[2] += contact.velocityCorrection[2];
            object->endpointVelocities[1].values[0] += object->gravityAcceleration.values[0];
            object->endpointVelocities[1].values[1] += object->gravityAcceleration.values[1];
            object->endpointVelocities[1].values[2] += object->gravityAcceleration.values[2];
            direction.values[0] = object->endpointPositions[1].values[0] -
                                  object->path.samplePositions[object->path.activeSample][0];
            direction.values[1] = object->endpointPositions[1].values[1] -
                                  object->path.samplePositions[object->path.activeSample][1];
            direction.values[2] = object->endpointPositions[1].values[2] -
                                  object->path.samplePositions[object->path.activeSample][2];
            if (TRIPWIRE_LENGTH(direction) > TRIPWIRE_ENDPOINT_TRAVEL_LIMIT) {
                endpointsTooFar = 1;
            }
        } else {
            object->endpointAngles[1] =
                (object->endpointAngles[1] + object->endpointAngleSteps[1]) & TRIPWIRE_ANGLE_MASK;
        }
        if (!object->endpointMoving[0] && !object->endpointMoving[1]) {
            object->phase = TRIPWIRE_ARMED;
        }
        InterpolateTrackAmbientColorAtPosition(&object->lighting,
                                               object->position.values[0],
                                               object->position.values[1],
                                               object->position.values[2],
                                               0);
        SelectStrongestLocalPointLights(&object->lighting,
                                        object->position.values[0],
                                        object->position.values[1],
                                        object->position.values[2]);
        if (endpointsTooFar) {
            object->phase = TRIPWIRE_REMOVING;
            detonate = 1;
            checkTripwire = 0;
        }
        break;
    case TRIPWIRE_ARMED:
        checkTripwire = 1;
        object->endpointAngles[0] =
            (object->endpointAngles[0] + object->endpointAngleSteps[0]) & TRIPWIRE_ANGLE_MASK;
        object->endpointAngles[1] =
            (object->endpointAngles[1] + object->endpointAngleSteps[1]) & TRIPWIRE_ANGLE_MASK;
        if (object->endpointScale < TRIPWIRE_ENDPOINT_SCALE_LIMIT) {
            object->endpointScale += TRIPWIRE_ENDPOINT_SCALE_STEP;
        }
        if (object->beamRadius < TRIPWIRE_BEAM_RADIUS_LIMIT) {
            object->beamRadius += TRIPWIRE_BEAM_RADIUS_STEP;
        }
        if (object->remainingArmedTicks) {
            object->remainingArmedTicks--;
        } else {
            object->phase = TRIPWIRE_REMOVING;
            detonate = 1;
        }
        break;
    case TRIPWIRE_REMOVING:
        if (object->soundHandle >= 0) {
            ClearSoundEffectUserData(object->soundHandle);
            object->soundHandle = TRIPWIRE_NO_SOUND;
        }
        g_nCombatEffectRemovalRequested = 1;
        break;
    }
    if (checkTripwire) {
        direction.values[0] =
            object->endpointPositions[0].values[0] - object->endpointPositions[1].values[0];
        direction.values[1] =
            object->endpointPositions[0].values[1] - object->endpointPositions[1].values[1];
        direction.values[2] =
            object->endpointPositions[0].values[2] - object->endpointPositions[1].values[2];
        length = TRIPWIRE_LENGTH(direction);
        guNormalize(&direction.values[0], &direction.values[1], &direction.values[2]);
        for (i = 0; i < g_nCollisionRacerLimit; i++) {
            relative.values[0] = g_adRacerPhysicsStates[i].chassisEndpoints[0][0] -
                                 object->endpointPositions[1].values[0];
            relative.values[1] = g_adRacerPhysicsStates[i].chassisEndpoints[0][1] -
                                 object->endpointPositions[1].values[1];
            relative.values[2] = g_adRacerPhysicsStates[i].chassisEndpoints[0][2] -
                                 object->endpointPositions[1].values[2];
            projection = DotProduct3(relative.values, direction.values);
            if (!(projection < 0.0 || projection > length)) {
                relative.values[0] =
                    direction.values[0] * projection + object->endpointPositions[1].values[0];
                relative.values[1] =
                    direction.values[1] * projection + object->endpointPositions[1].values[1];
                relative.values[2] =
                    direction.values[2] * projection + object->endpointPositions[1].values[2];
                relative.values[0] =
                    g_adRacerPhysicsStates[i].chassisEndpoints[0][0] - relative.values[0];
                relative.values[1] =
                    g_adRacerPhysicsStates[i].chassisEndpoints[0][1] - relative.values[1];
                relative.values[2] =
                    g_adRacerPhysicsStates[i].chassisEndpoints[0][2] - relative.values[2];
                if (TRIPWIRE_LENGTH(relative) < TRIPWIRE_TRIGGER_DISTANCE) {
                    object->phase = TRIPWIRE_REMOVING;
                    detonate = 1;
                    break;
                }
            }
        }
    }
    if (detonate) {
        explosionDirection[1] = object->gravityAcceleration.values[0];
        explosionDirection[2] = object->gravityAcceleration.values[1];
        explosionDirection[3] = object->gravityAcceleration.values[2];
        CreateSpinningAreaBlast(object->endpointPositions[0].values, explosionDirection, 0, 0);
        CreateSpinningAreaBlast(object->endpointPositions[1].values, explosionDirection, 0, 0);
    }
    if (!g_nCombatEffectRemovalRequested) {
        UpdateObjectProxSfx(TRIPWIRE_IDLE_SOUND, object->position.values, &object->soundHandle);
    }
}
