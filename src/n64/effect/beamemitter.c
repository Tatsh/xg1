#include "n64/effect/beamemitter.h"

#include "common/memory.h"
#include "gu.h"

void UpdateDeployableBeamEmitter(DeployableBeamEmitterPrefixCandidate *object, void *previous) {
    RacerMovementContactCandidate contact;
    f32 explosionUp[4];
    f32 oldPosition[3];
    f32 direction[3];
    f32 relative[3];
    f32 length;
    f32 projection;
    s32 index;
    DeployableBeamEmitterPrefixCandidate *emitter = object;

    (void)previous;
    switch (object->phase) {
    case BEAM_EMITTER_TRAVELLING:
        object->modelScale += BEAM_EMITTER_SCALE_STEP;
        if (object->modelScale > BEAM_EMITTER_SCALE_LIMIT) {
            object->modelScale = BEAM_EMITTER_SCALE_MAXIMUM;
        }
        memcpy(oldPosition, emitter->position, sizeof(oldPosition));
        object->unrecoveredTravelValue -= BEAM_EMITTER_TRAVEL_VALUE_STEP;
        emitter->position[0] += object->velocity[0];
        emitter->position[1] += object->velocity[1];
        emitter->position[2] += object->velocity[2];
        memcpy(direction, emitter->position, sizeof(direction));
        ResolveTrackPathProbeBranches(&object->path, direction, object->upVector);
        object->velocity[0] += object->upVector[0];
        object->velocity[1] += object->upVector[1];
        object->velocity[2] += object->upVector[2];
        RunActiveTrackMovementProbe(
            oldPosition, emitter->position, BEAM_EMITTER_PROBE_RADIUS, &contact);
        if (contact.velocityCorrection[0] != 0.0 || contact.velocityCorrection[1] != 0.0 ||
            contact.velocityCorrection[2] != 0.0) {
            if (contact.kind != BEAM_EMITTER_NO_CONTACT) {
                if (contact.kind == BEAM_EMITTER_ATTACH_CONTACT) {
                    object->phase = BEAM_EMITTER_EXPANDING;
                    object->velocity[0] = -contact.velocityCorrection[0];
                    object->velocity[1] = -contact.velocityCorrection[1];
                    object->velocity[2] = -contact.velocityCorrection[2];
                    CrossProductWithXAxisFallback(
                        object->forwardDirection, object->velocity, direction);
                    CrossProductWithXAxisFallback(
                        direction, object->velocity, object->forwardDirection);
                    if (object->forwardDirection[0] == 0.0f &&
                        object->forwardDirection[1] == 0.0f &&
                        object->forwardDirection[2] == 0.0f) {
                        object->forwardDirection[0] = BEAM_EMITTER_AXIS_FALLBACK;
                    }
                } else {
                    object->velocity[0] += contact.velocityCorrection[0];
                    object->velocity[1] += contact.velocityCorrection[1];
                    object->velocity[2] += contact.velocityCorrection[2];
                }
            }
        } else if (!g_nFinishDetectionDisabled) {
            direction[0] =
                emitter->position[0] - object->path.samplePositions[object->path.activeSample][0];
            direction[1] =
                emitter->position[1] - object->path.samplePositions[object->path.activeSample][1];
            direction[2] =
                emitter->position[2] - object->path.samplePositions[object->path.activeSample][2];
            length = __builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                                     direction[2] * direction[2]);
            if (length > BEAM_EMITTER_TRAVEL_LIMIT) {
                object->phase = BEAM_EMITTER_COLLAPSING;
                object->phaseTicks = BEAM_EMITTER_COLLAPSE_TICKS;
            }
        }
        break;
    case BEAM_EMITTER_EXPANDING:
        object->rotationDegrees += BEAM_EMITTER_ROTATION_STEP;
        object->modelOffset[1] += BEAM_EMITTER_RISE_STEP;
        object->radius += BEAM_EMITTER_RADIUS_STEP;
        if (object->radius >= BEAM_EMITTER_RADIUS_LIMIT) {
            object->phase = BEAM_EMITTER_ACTIVE;
            object->phaseTicks = BEAM_EMITTER_ACTIVE_PHASE_TICKS;
            object->color[0] = BEAM_EMITTER_INITIAL_RED;
            object->color[1] = BEAM_EMITTER_INITIAL_GREEN;
            object->pulseAngle = 0;
            object->color[2] = 0;
            object->unrecoveredColorControl = BEAM_EMITTER_EXPANDED_COLOR_CONTROL;
            object->triggeringRacerMask = 0;
            object->radius = BEAM_EMITTER_RADIUS_MAXIMUM;
        }
        break;
    case BEAM_EMITTER_ACTIVE:
        object->rotationDegrees += BEAM_EMITTER_ROTATION_STEP;
        object->pulseAngle += BEAM_EMITTER_PULSE_STEP;
        object->radius = (sins((u16)object->pulseAngle) * BEAM_EMITTER_RADIUS_PULSE_AMPLITUDE /
                          BEAM_EMITTER_SINE_DIVISOR) +
                         BEAM_EMITTER_RADIUS_LIMIT;
        object->color[0] = BEAM_EMITTER_RED_PULSE_CENTER -
                           sins((u16)object->pulseAngle) / BEAM_EMITTER_RED_PULSE_DIVISOR;
        for (index = 0; index < g_nCollisionRacerLimit; index++) {
            RacerPhysicsStateCandidate *racer = &g_adRacerPhysicsStates[index];
            direction[0] = racer->position[0] - emitter->position[0];
            direction[1] = racer->position[1] - emitter->position[1];
            direction[2] = racer->position[2] - emitter->position[2];
            if (__builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                                direction[2] * direction[2]) < object->radius) {
                object->phase = BEAM_EMITTER_COLLAPSING;
                object->phaseTicks = BEAM_EMITTER_COLLAPSE_TICKS;
                object->triggeringRacerMask = 1U << index;
                break;
            }
        }
        if (g_sRacerShotPool.activeCount) {
            for (index = 0; index < RACER_SHOT_CAPACITY; index++) {
                if (g_sRacerShotPool.states[index] == RACER_SHOT_FLYING) {
                    f32 offsetX = g_sRacerShotPool.positions[index][0] - emitter->position[0];
                    f32 offsetY = g_sRacerShotPool.positions[index][1] - emitter->position[1];
                    f32 offsetZ = g_sRacerShotPool.positions[index][2] - emitter->position[2];

                    if (__builtin_sqrtf(offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ) <
                        object->radius) {
                        g_sRacerShotPool.states[index] = RACER_SHOT_IMPACT;
                        g_sRacerShotPool.remainingTicks[index] = RACER_SHOT_IMPACT_STAGES - 1;
                        g_sRacerShotPool.impactTicks[index] = 0;
                        object->health -= g_sRacerShotPool.damage[index];
                        break;
                    }
                }
            }
        }
        for (index = 0; index < RACER_BEAM_CAPACITY; index++) {
            if (g_sRacerBeamPool.states[index] == RACER_BEAM_ACTIVE) {
                RacerPhysicsStateCandidate *racer = g_sRacerBeamPool.owners[index];
                direction[0] = racer->weaponAimDirection[0] * RACER_BEAM_WORLD_LENGTH_SCALE *
                               g_sRacerBeamPool.lengths[index];
                direction[1] = racer->weaponAimDirection[1] * RACER_BEAM_WORLD_LENGTH_SCALE *
                               g_sRacerBeamPool.lengths[index];
                direction[2] = racer->weaponAimDirection[2] * RACER_BEAM_WORLD_LENGTH_SCALE *
                               g_sRacerBeamPool.lengths[index];
                length = __builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                                         direction[2] * direction[2]);
                NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
                relative[0] = emitter->position[0] - racer->chassisEndpoints[0][0];
                relative[1] = emitter->position[1] - racer->chassisEndpoints[0][1];
                relative[2] = emitter->position[2] - racer->chassisEndpoints[0][2];
                projection = DotProduct3(relative, direction);
                if (projection < length + object->radius) {
                    relative[0] = direction[0] * projection + racer->chassisEndpoints[0][0];
                    relative[1] = direction[1] * projection + racer->chassisEndpoints[0][1];
                    relative[2] = direction[2] * projection + racer->chassisEndpoints[0][2];
                    relative[0] = emitter->position[0] - relative[0];
                    relative[1] = emitter->position[1] - relative[1];
                    relative[2] = emitter->position[2] - relative[2];
                    if (__builtin_sqrtf(relative[0] * relative[0] + relative[1] * relative[1] +
                                        relative[2] * relative[2]) < object->radius) {
                        object->health -= BEAM_EMITTER_BEAM_DAMAGE;
                        g_sRacerBeamPool.lengths[index] =
                            (projection - object->radius) * RACER_BEAM_LENGTH_FROM_DISTANCE;
                        relative[0] = racer->chassisEndpoints[0][0] +
                                      racer->weaponAimDirection[0] * RACER_BEAM_WORLD_LENGTH_SCALE *
                                          g_sRacerBeamPool.lengths[index];
                        relative[1] = racer->chassisEndpoints[0][1] +
                                      racer->weaponAimDirection[1] * RACER_BEAM_WORLD_LENGTH_SCALE *
                                          g_sRacerBeamPool.lengths[index];
                        relative[2] = racer->chassisEndpoints[0][2] +
                                      racer->weaponAimDirection[2] * RACER_BEAM_WORLD_LENGTH_SCALE *
                                          g_sRacerBeamPool.lengths[index];
                        DispatchRacerShotOperation(0, relative, RACER_SHOT_OPERATION_IMPACT);
                        break;
                    }
                }
            }
        }
        if (object->remainingActiveTicks == 0 || --object->remainingActiveTicks == 0 ||
            object->health <= 0.0) {
            object->phase = BEAM_EMITTER_COLLAPSING;
            object->phaseTicks = BEAM_EMITTER_COLLAPSE_TICKS;
        }
        break;
    case BEAM_EMITTER_COLLAPSING:
        object->rotationDegrees += BEAM_EMITTER_COLLAPSE_ROTATION_STEP;
        object->modelOffset[1] -= BEAM_EMITTER_COLLAPSE_DROP;
        if (--object->phaseTicks == 0) {
            object->phase = BEAM_EMITTER_DETONATING;
        }
        break;
    case BEAM_EMITTER_DETONATING:
        explosionUp[1] = object->upVector[0];
        explosionUp[2] = object->upVector[1];
        explosionUp[3] = object->upVector[2];
        CreateStaggeredShockwaveBurst(emitter->position,
                                      explosionUp,
                                      object->forwardDirection,
                                      object->triggeringRacerMask,
                                      BEAM_EMITTER_BURST_STORED_OPTION);
        object->phase = BEAM_EMITTER_REMOVING;
        break;
    case BEAM_EMITTER_REMOVING:
        g_nCombatEffectRemovalRequested = 1;
        break;
    }
}
