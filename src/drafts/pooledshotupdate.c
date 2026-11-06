#include "../common/pooledshots.h"
#include "../common/racer.h"
#include "../common/vector.h"
#include "memory.h"
#include "weaponupdate.h"

void UpdatePooledRacerShots(void) {
    f32 normal[3];
    f32 start[3];
    f32 end[3];
    f32 direction[3];
    f32 offset[3];
    f32 relative[3];
    f32 alignment;
    f32 distance;
    f32 speedScale;
    f64 along;
    s32 slot;
    s32 index;
    s32 target;
    s32 hit;
    RacerPhysicsStateCandidate *racer;
    RacerPhysicsStateCandidate *owner;

    for (slot = 0; slot < RACER_BEAM_CAPACITY; slot++) {
        if (g_sRacerBeamPool.states[slot] != RACER_BEAM_ACTIVE) {
            continue;
        }
        if (g_anRacerBeamRefreshRequests[slot] == RACER_BEAM_REFRESH_REQUESTED) {
            target = -1;
            alignment = RACER_BEAM_TARGET_ALIGNMENT;
            g_anRacerBeamRefreshRequests[slot] = 0;
            owner = g_sRacerBeamPool.owners[slot];
            for (index = 0; index < g_nCollisionRacerLimit; index++) {
                racer = &g_adRacerPhysicsStates[index];
                if (racer == owner || racer->transparency > RACER_BEAM_TARGET_TRANSPARENCY_LIMIT) {
                    continue;
                }
                direction[0] = racer->position[0] - owner->chassisEndpoints[0][0];
                direction[1] = racer->position[1] - owner->chassisEndpoints[0][1];
                direction[2] = racer->position[2] - owner->chassisEndpoints[0][2];
                distance = DotProduct3(direction, owner->weaponAimDirection);
                if (distance <= 0.0 ||
                    distance > g_sRacerBeamPool.lengths[slot] * RACER_BEAM_WORLD_LENGTH_SCALE) {
                    continue;
                }
                NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
                distance = DotProduct3(direction, owner->weaponAimDirection);
                if (alignment < distance) {
                    alignment = distance;
                    target = index;
                }
            }
            if (target == -1) {
                memcpy(direction, owner->weaponAimDirection, sizeof(direction));
            } else {
                direction[0] =
                    g_adRacerPhysicsStates[target].position[0] - owner->chassisEndpoints[0][0];
                direction[1] =
                    g_adRacerPhysicsStates[target].position[1] - owner->chassisEndpoints[0][1];
                direction[2] =
                    g_adRacerPhysicsStates[target].position[2] - owner->chassisEndpoints[0][2];
                NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
            }
            g_sRacerBeamPool.directions[slot][0] = direction[0];
            g_sRacerBeamPool.directions[slot][1] = direction[1];
            g_sRacerBeamPool.directions[slot][2] = direction[2];
            direction[0] *= g_sRacerBeamPool.lengths[slot] * RACER_BEAM_WORLD_LENGTH_SCALE;
            direction[1] *= g_sRacerBeamPool.lengths[slot] * RACER_BEAM_WORLD_LENGTH_SCALE;
            direction[2] *= g_sRacerBeamPool.lengths[slot] * RACER_BEAM_WORLD_LENGTH_SCALE;
            memcpy(start, owner->chassisEndpoints[0], sizeof(start));
            end[0] = start[0] + direction[0];
            end[1] = start[1] + direction[1];
            end[2] = start[2] + direction[2];
            distance = __builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                                       direction[2] * direction[2]);
            NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
            hit = 0;
            for (index = 0; index < g_nCollisionRacerLimit; index++) {
                racer = &g_adRacerPhysicsStates[index];
                if (racer == owner) {
                    continue;
                }
                offset[0] = racer->position[0] - start[0];
                offset[1] = racer->position[1] - start[1];
                offset[2] = racer->position[2] - start[2];
                along = DotProduct3(offset, direction);
                if (!(0.0 < along && along < distance + RACER_BEAM_HIT_RADIUS)) {
                    continue;
                }
                offset[0] = direction[0] * (f32)along + owner->chassisEndpoints[0][0];
                offset[1] = direction[1] * (f32)along + owner->chassisEndpoints[0][1];
                offset[2] = direction[2] * (f32)along + owner->chassisEndpoints[0][2];
                offset[0] = racer->position[0] - offset[0];
                offset[1] = racer->position[1] - offset[1];
                offset[2] = racer->position[2] - offset[2];
                if (__builtin_sqrtf(offset[0] * offset[0] + offset[1] * offset[1] +
                                    offset[2] * offset[2]) < RACER_BEAM_HIT_RADIUS) {
                    ApplyRacerImpactDamage(racer, direction, RACER_BEAM_DAMAGE);
                    speedScale = RACER_BEAM_HIT_SPEED_SCALE;
                    g_sRacerBeamPool.lengths[slot] =
                        (along - RACER_BEAM_HIT_RADIUS) * RACER_BEAM_LENGTH_FROM_DISTANCE;
                    racer->velocity[0] *= speedScale;
                    racer->velocity[1] *= speedScale;
                    racer->velocity[2] *= speedScale;
                    racer->previousVelocity[0] *= speedScale;
                    racer->previousVelocity[1] *= speedScale;
                    racer->previousVelocity[2] *= speedScale;
                    racer->inputEffectFrames = RACER_SHOT_INPUT_EFFECT_FRAMES;
                    if (g_sRacerBeamPool.lengths[slot] <= 0.0) {
                        g_sRacerBeamPool.lengths[slot] = RACER_BEAM_MINIMUM_LENGTH;
                    }
                    end[0] = start[0] + direction[0] * (g_sRacerBeamPool.lengths[slot] *
                                                        RACER_BEAM_WORLD_LENGTH_SCALE);
                    end[1] = start[1] + direction[1] * (g_sRacerBeamPool.lengths[slot] *
                                                        RACER_BEAM_WORLD_LENGTH_SCALE);
                    end[2] = start[2] + direction[2] * (g_sRacerBeamPool.lengths[slot] *
                                                        RACER_BEAM_WORLD_LENGTH_SCALE);
                    DispatchRacerShotOperation(0, end, RACER_SHOT_OPERATION_IMPACT);
                    hit = 1;
                    break;
                }
            }
            if (!hit && ResolveCurrentTrackSegmentCollision(start, end, normal)) {
                DispatchRacerShotOperation(0, end, RACER_SHOT_OPERATION_IMPACT);
                offset[0] = end[0] - start[0];
                offset[1] = end[1] - start[1];
                offset[2] = end[2] - start[2];
                distance = __builtin_sqrtf(offset[0] * offset[0] + offset[1] * offset[1] +
                                           offset[2] * offset[2]);
                g_sRacerBeamPool.lengths[slot] = distance * RACER_BEAM_LENGTH_FROM_DISTANCE;
            }
        } else {
            g_sRacerBeamPool.states[slot] = 0;
            g_anUnrecoveredBeamResetState[slot] = 0;
            g_sRacerBeamPool.owners[slot] = 0;
        }
    }
    if (g_sRacerShotPool.activeCount) {
        for (slot = 0; slot < RACER_SHOT_CAPACITY; slot++) {
            if (!g_sRacerShotPool.states[slot]) {
                continue;
            }
            if (--g_sRacerShotPool.remainingTicks[slot] == 0) {
                g_sRacerShotPool.states[slot] = 0;
                g_sRacerShotPool.activeCount--;
                continue;
            }
            if (g_sRacerShotPool.states[slot] == RACER_SHOT_IMPACT) {
                if (g_sRacerShotPool.remainingTicks[slot] & 1) {
                    g_sRacerShotPool.impactTicks[slot]++;
                }
                continue;
            }
            memcpy(start, g_sRacerShotPool.positions[slot], sizeof(start));
            g_sRacerShotPool.positions[slot][0] += g_sRacerShotPool.velocities[slot][0];
            g_sRacerShotPool.positions[slot][1] += g_sRacerShotPool.velocities[slot][1];
            g_sRacerShotPool.positions[slot][2] += g_sRacerShotPool.velocities[slot][2];
            hit = ResolveCurrentTrackSegmentCollision(
                start, g_sRacerShotPool.positions[slot], normal);
            if (hit) {
                g_sRacerShotPool.remainingTicks[slot] = RACER_SHOT_IMPACT_STAGES - 1;
                g_sRacerShotPool.states[slot] = RACER_SHOT_IMPACT;
                g_sRacerShotPool.impactTicks[slot] = 0;
            }
            if (hit) {
                continue;
            }
            for (index = 0; index < g_nCollisionRacerLimit; index++) {
                racer = &g_adRacerPhysicsStates[index];
                relative[0] = racer->position[0] - g_sRacerShotPool.positions[slot][0];
                relative[1] = racer->position[1] - g_sRacerShotPool.positions[slot][1];
                relative[2] = racer->position[2] - g_sRacerShotPool.positions[slot][2];
                distance = __builtin_sqrtf(relative[0] * relative[0] + relative[1] * relative[1] +
                                           relative[2] * relative[2]);
                if (distance < RACER_SHOT_HIT_RADIUS) {
                    NormalizeVectorComponentsOrZero(&relative[0], &relative[1], &relative[2]);
                    relative[0] *= RACER_SHOT_IMPACT_IMPULSE;
                    relative[1] *= RACER_SHOT_IMPACT_IMPULSE;
                    relative[2] *= RACER_SHOT_IMPACT_IMPULSE;
                    offset[0] = relative[0];
                    offset[1] = relative[1];
                    offset[2] = relative[2];
                    ApplyRacerImpactDamage(racer, offset, g_sRacerShotPool.damage[slot]);
                    speedScale = RACER_SHOT_HIT_SPEED_SCALE;
                    racer->velocity[0] *= speedScale;
                    racer->velocity[1] *= speedScale;
                    racer->velocity[2] *= speedScale;
                    racer->previousVelocity[0] *= speedScale;
                    racer->previousVelocity[1] *= speedScale;
                    racer->previousVelocity[2] *= speedScale;
                    racer->inputEffectFrames = RACER_SHOT_INPUT_EFFECT_FRAMES;
                    g_sRacerShotPool.remainingTicks[slot] = RACER_SHOT_IMPACT_STAGES - 1;
                    g_sRacerShotPool.states[slot] = RACER_SHOT_IMPACT;
                    g_sRacerShotPool.impactTicks[slot] = 0;
                    break;
                }
            }
        }
    }
}
