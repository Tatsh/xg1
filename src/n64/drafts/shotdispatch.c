#include "shotdispatch.h"

#include "common/libultra/include/memory.h"

/* @stub Exact instruction matching remains unfinished. */
s32 DispatchRacerShotOperation(RacerPhysicsStateCandidate *racer, f32 position[3], s32 operation) {
    f32 lateral[3];
    f32 damage[RACER_SHOT_DAMAGE_PROFILE_COUNT] = {
        RACER_SHOT_BEAM_DAMAGE, RACER_SHOT_LARGE_DAMAGE, RACER_SHOT_SMALL_DAMAGE};
    f32 direction[3];
    f32 lead[3];
    f32 alignment;
    f32 candidateAlignment;
    f32 projection;
    f32 targetProjection;
    f32 speed;
    f64 leadTime;
    s32 index;
    s32 slot;
    s32 target;
    s32 barrelOffset;

    switch (operation) {
    case RACER_SHOT_OPERATION_FIXED_IMPACT_FIRST:
    case RACER_SHOT_OPERATION_FIXED_IMPACT_LAST:
    case RACER_SHOT_OPERATION_IMPACT:
        if (g_sRacerShotPool.activeCount == RACER_SHOT_CAPACITY) {
            break;
        }
        for (index = 0; index < RACER_SHOT_CAPACITY; index++) {
            if (!g_sRacerShotPool.states[index]) {
                g_sRacerShotPool.positions[index][0] = position[0];
                g_sRacerShotPool.positions[index][1] = position[1];
                g_sRacerShotPool.positions[index][2] = position[2];
                if (operation == RACER_SHOT_OPERATION_IMPACT) {
                    g_sRacerShotPool.positions[index][0] +=
                        GenerateBoundedGameRandom(RACER_SHOT_IMPACT_RANDOM_RANGE) -
                        RACER_SHOT_IMPACT_RANDOM_CENTER;
                    g_sRacerShotPool.positions[index][1] +=
                        GenerateBoundedGameRandom(RACER_SHOT_IMPACT_RANDOM_RANGE) -
                        RACER_SHOT_IMPACT_RANDOM_CENTER;
                    g_sRacerShotPool.positions[index][2] +=
                        GenerateBoundedGameRandom(RACER_SHOT_IMPACT_RANDOM_RANGE) -
                        RACER_SHOT_IMPACT_RANDOM_CENTER;
                }
                g_sRacerShotPool.remainingTicks[index] = RACER_SHOT_IMPACT_STAGES - 1;
                g_sRacerShotPool.states[index] = RACER_SHOT_IMPACT;
                g_sRacerShotPool.impactTicks[index] = 0;
                g_sRacerShotPool.meshKinds[index] = operation;
                g_sRacerShotPool.activeCount++;
                break;
            }
        }
        break;
    case RACER_SHOT_OPERATION_BEAM:
        slot = -1;
        for (index = 0; index < RACER_BEAM_CAPACITY; index++) {
            if (g_sRacerBeamPool.owners[index] == racer) {
                slot = index;
                break;
            }
        }
        if (slot == -1) {
            for (index = 0; index < RACER_BEAM_CAPACITY; index++) {
                if (!g_sRacerBeamPool.states[index]) {
                    slot = index;
                    g_sRacerBeamPool.unrecoveredResetState[index] = 0;
                    g_sRacerBeamPool.lengths[index] = 0;
                    break;
                }
            }
        }
        /* The original indexes -1 when no owner or free beam exists. */
        g_sRacerBeamPool.refreshRequests[slot] = RACER_BEAM_REFRESH_REQUESTED;
        g_sRacerBeamPool.lengths[slot] += RACER_BEAM_EXTENSION_PER_REQUEST;
        if (g_sRacerBeamPool.lengths[slot] >= RACER_BEAM_MAXIMUM_LENGTH) {
            g_sRacerBeamPool.lengths[slot] = RACER_BEAM_MAXIMUM_LENGTH_FLOAT;
        }
        g_sRacerBeamPool.states[slot] = RACER_BEAM_ACTIVE;
        g_sRacerBeamPool.owners[slot] = racer;
        g_sRacerBeamPool.directions[slot][0] = racer->weaponAimDirection[0];
        g_sRacerBeamPool.directions[slot][1] = racer->weaponAimDirection[1];
        g_sRacerBeamPool.directions[slot][2] = racer->weaponAimDirection[2];
        return 1;
    case RACER_SHOT_OPERATION_LARGE:
    case RACER_SHOT_OPERATION_SMALL:
        if (g_sRacerShotPool.activeCount == RACER_SHOT_CAPACITY) {
            break;
        }
        target = -1;
        alignment = RACER_BEAM_TARGET_ALIGNMENT;
        targetProjection = 0;
        for (index = 0; index < g_nCollisionRacerLimit; index++) {
            RacerPhysicsStateCandidate *candidate = &g_adRacerPhysicsStates[index];
            if (candidate == racer ||
                candidate->transparency > RACER_BEAM_TARGET_TRANSPARENCY_LIMIT) {
                continue;
            }
            direction[0] = candidate->position[0] - racer->chassisEndpoints[0][0];
            direction[1] = candidate->position[1] - racer->chassisEndpoints[0][1];
            direction[2] = candidate->position[2] - racer->chassisEndpoints[0][2];
            projection = DotProduct3(direction, racer->weaponAimDirection);
            if (projection <= 0.0 || projection > RACER_SHOT_TARGET_DISTANCE_LIMIT) {
                continue;
            }
            NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
            candidateAlignment = DotProduct3(direction, racer->weaponAimDirection);
            if (alignment < candidateAlignment) {
                alignment = candidateAlignment;
                targetProjection = projection;
                target = index;
            }
        }
        if (target == -1) {
            memcpy(direction, racer->weaponAimDirection, sizeof(direction));
        } else {
            speed = sqrtf(racer->frameDisplacement[0] * racer->frameDisplacement[0] +
                          racer->frameDisplacement[1] * racer->frameDisplacement[1] +
                          racer->frameDisplacement[2] * racer->frameDisplacement[2]);
            speed += RACER_SHOT_FORWARD_SPEED;
            speed = targetProjection / speed;
            leadTime = speed * RACER_SHOT_TARGET_LEAD_SCALE;
            lead[0] = (g_adRacerPhysicsStates[target].velocity[0] +
                       g_adRacerPhysicsStates[target].previousVelocity[0]) *
                      leadTime;
            lead[1] = (g_adRacerPhysicsStates[target].velocity[1] +
                       g_adRacerPhysicsStates[target].previousVelocity[1]) *
                      leadTime;
            lead[2] = (g_adRacerPhysicsStates[target].velocity[2] +
                       g_adRacerPhysicsStates[target].previousVelocity[2]) *
                      leadTime;
            direction[0] = g_adRacerPhysicsStates[target].position[0] + lead[0] -
                           racer->chassisEndpoints[0][0];
            direction[1] = g_adRacerPhysicsStates[target].position[1] + lead[1] -
                           racer->chassisEndpoints[0][1];
            direction[2] = g_adRacerPhysicsStates[target].position[2] + lead[2] -
                           racer->chassisEndpoints[0][2];
            NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
        }
        for (index = 0; index < RACER_SHOT_CAPACITY; index++) {
            if (g_sRacerShotPool.states[index]) {
                continue;
            }
            g_sRacerShotPool.upVectors[index][0] = -racer->gravity.acceleration[0];
            g_sRacerShotPool.upVectors[index][1] = -racer->gravity.acceleration[1];
            g_sRacerShotPool.upVectors[index][2] = -racer->gravity.acceleration[2];
            CrossProductWithXAxisFallback(direction, g_sRacerShotPool.upVectors[index], lateral);
            CrossProductWithXAxisFallback(lateral, direction, g_sRacerShotPool.upVectors[index]);
            NormalizeVectorComponentsUnchecked(&g_sRacerShotPool.upVectors[index][0],
                                               &g_sRacerShotPool.upVectors[index][1],
                                               &g_sRacerShotPool.upVectors[index][2]);
            if (operation == RACER_SHOT_OPERATION_SMALL) {
                barrelOffset = racer->primaryWeaponBarrelSide ? RACER_SHOT_BARREL_OFFSET :
                                                                -RACER_SHOT_BARREL_OFFSET;
                g_sRacerShotPool.positions[index][0] =
                    racer->chassisEndpoints[0][0] + racer->lateralDirection[0] * barrelOffset;
                g_sRacerShotPool.positions[index][1] =
                    racer->chassisEndpoints[0][1] + racer->lateralDirection[1] * barrelOffset;
                g_sRacerShotPool.positions[index][2] =
                    racer->chassisEndpoints[0][2] + racer->lateralDirection[2] * barrelOffset;
                racer->primaryWeaponBarrelSide ^= 1;
            } else {
                g_sRacerShotPool.positions[index][0] = racer->chassisEndpoints[0][0];
                g_sRacerShotPool.positions[index][1] = racer->chassisEndpoints[0][1];
                g_sRacerShotPool.positions[index][2] = racer->chassisEndpoints[0][2];
            }
            speed = sqrtf(racer->frameDisplacement[0] * racer->frameDisplacement[0] +
                          racer->frameDisplacement[1] * racer->frameDisplacement[1] +
                          racer->frameDisplacement[2] * racer->frameDisplacement[2]);
            g_sRacerShotPool.positions[index][1] += RACER_SHOT_SPAWN_HEIGHT;
            speed += RACER_SHOT_FORWARD_SPEED;
            g_sRacerShotPool.velocities[index][0] = direction[0] * speed;
            g_sRacerShotPool.velocities[index][1] = direction[1] * speed;
            g_sRacerShotPool.velocities[index][2] = direction[2] * speed;
            CrossProductWithXAxisFallback(g_sRacerShotPool.velocities[index],
                                          g_sRacerShotPool.upVectors[index],
                                          g_sRacerShotPool.lateralVectors[index]);
            g_sRacerShotPool.remainingTicks[index] = RACER_SHOT_INITIAL_TICKS;
            g_sRacerShotPool.states[index] = RACER_SHOT_FLYING;
            g_sRacerShotPool.damage[index] = damage[operation];
            g_sRacerShotPool.meshKinds[index] = operation;
            g_sRacerShotPool.activeCount++;
            break;
        }
        return 1;
    }
    return 0;
}
