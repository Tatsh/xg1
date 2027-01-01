#include "n64/weapon/weaponprojectile.h"

void UpdateRacerWeaponProjectile(RacerWeaponProjectileCandidate *effect, void *previous) {
    RacerWeaponProjectileCandidate *object;
    RacerMovementContactCandidate contact;
    f32 explosionDirection[4];
    TrackPathProbeCandidate probe;
    ProjectileVector3 direction;
    ProjectileVector3 side;
    ProjectileVector3 relative;
    RacerPhysicsStateCandidate *owner;
    RacerWeaponProjectileCandidate *sibling;
    ProjectileFormationPrefixCandidate *formation;
    s32 skippedCollision;
    s32 i, j, index;
    s32 oldHandle;
    s32 angle;
    f32 *up;
    f32 length, dot, bestDistance, sine, cosine, radius;
    object = effect;
    object->updateTrail ^= 1;
    skippedCollision = 0;
    owner = object->owner;
    if (object->kind != PROJECTILE_EXPIRED) {
        PROJECTILE_COPY(direction, effect->position);
        effect->position.values[0] += object->velocity.values[0];
        effect->position.values[1] += object->velocity.values[1];
        effect->position.values[2] += object->velocity.values[2];
        RunActiveTrackMovementProbe(
            &direction.values[0], &effect->position.values[0], PROJECTILE_PROBE_RADIUS, &contact);
        direction.values[0] = object->velocity.values[0] + contact.velocityCorrection[0];
        direction.values[1] = object->velocity.values[1] + contact.velocityCorrection[1];
        direction.values[2] = object->velocity.values[2] + contact.velocityCorrection[2];
        PROJECTILE_NORMALIZE(direction);
        object->velocity.values[0] = direction.values[0] * PROJECTILE_SPEED;
        object->velocity.values[1] = direction.values[1] * PROJECTILE_SPEED;
        object->velocity.values[2] = direction.values[2] * PROJECTILE_SPEED;
    }
    PROJECTILE_COPY(direction, effect->position);
    probe.activeSample = object->activePathSample;
    probe.nodeIndices[0] = object->pathNodes[0];
    probe.nodeIndices[1] = object->pathNodes[1];
    ResolveTrackPathProbeBranches(&probe, &direction.values[0], &side.values[0]);
    object->activePathSample = probe.activeSample;
    object->pathNodes[0] = probe.nodeIndices[0];
    object->pathNodes[1] = probe.nodeIndices[1];
    CrossProductWithXAxisFallback(probe.sampleDirections[probe.activeSample],
                                  probe.sampleLateralDirections[probe.activeSample],
                                  &side.values[0]);
    PROJECTILE_NORMALIZE(side);
    up = probe.sampleUpVectors[probe.activeSample];
    length = sqrtf(up[0] * up[0] + up[1] * up[1] + up[2] * up[2]);
    side.values[0] *= length;
    side.values[1] *= length;
    side.values[2] *= length;
    explosionDirection[1] = side.values[0];
    explosionDirection[2] = side.values[1];
    explosionDirection[3] = side.values[2];
    object->velocity.values[0] += side.values[0] * 2;
    object->velocity.values[1] += side.values[1] * 2;
    object->velocity.values[2] += side.values[2] * 2;
    if (object->kind != PROJECTILE_EXPIRED) {
        SetReusableLensFlarePosition(&effect->position.values[0], object->lensFlareIndex);
    }
    switch (object->kind) {
    case PROJECTILE_TRACK_IMPACT_FIRST:
    case PROJECTILE_TRACK_IMPACT_FIRST + 1:
    case PROJECTILE_TRACK_IMPACT_FIRST + 2:
    case PROJECTILE_TRACK_IMPACT_FIRST + 3:
    case PROJECTILE_TRACK_IMPACT_LAST:
        if (contact.kind > 0) {
            if (object->impactDelay) {
                goto reduceDelay;
            }
            CreateAreaExplosionWithDebris(&effect->position.values[0],
                                          explosionDirection,
                                          object->excludedRacerMask,
                                          object->kind);
            object->kind = PROJECTILE_EXPIRED;
            object->lifetime = object->trailPointCount;
            skippedCollision = 1;
            ReleaseReusableLensFlare(object->lensFlareIndex);
        }
        break;
    case PROJECTILE_HOMING_FIRST:
    case PROJECTILE_HOMING_FIRST + 1:
    case PROJECTILE_HOMING_FIRST + 2:
    case PROJECTILE_HOMING_FIRST + 3:
    case PROJECTILE_HOMING_LAST:
        if (object->target) {
            direction.values[0] = object->target->position[0] - effect->position.values[0];
            direction.values[1] = object->target->position[1] - effect->position.values[1];
            direction.values[2] = object->target->position[2] - effect->position.values[2];
            NormalizeVectorComponentsOrZero(
                &direction.values[0], &direction.values[1], &direction.values[2]);
            PROJECTILE_COPY(side, object->velocity);
            PROJECTILE_NORMALIZE(side);
            cosine = DotProduct3(&direction.values[0], &side.values[0]);
            if (cosine < PROJECTILE_LOCK_MIN_DOT) {
                object->target = 0;
                break;
            }
            direction.values[0] /= cosine;
            direction.values[1] /= cosine;
            direction.values[2] /= cosine;
            direction.values[0] -= side.values[0];
            direction.values[1] -= side.values[1];
            direction.values[2] -= side.values[2];
            if (PROJECTILE_LENGTH(direction) > PROJECTILE_STEERING_LIMIT) {
                PROJECTILE_NORMALIZE(direction);
                direction.values[0] *= PROJECTILE_STEERING_LIMIT;
                direction.values[1] *= PROJECTILE_STEERING_LIMIT;
                direction.values[2] *= PROJECTILE_STEERING_LIMIT;
            }
            object->velocity.values[0] += direction.values[0] * PROJECTILE_SPEED;
            object->velocity.values[1] += direction.values[1] * PROJECTILE_SPEED;
            object->velocity.values[2] += direction.values[2] * PROJECTILE_SPEED;
            if (object->trackingSoundTicks >= 0) {
                object->trackingSoundTicks++;
                if (object->trackingSoundTicks >= PROJECTILE_TRACKING_SOUND_INTERVAL) {
                    PlaySpatialSoundWithParameters(effect->position.values[0],
                                                   effect->position.values[1],
                                                   effect->position.values[2],
                                                   object->velocity.values[0],
                                                   object->velocity.values[1],
                                                   object->velocity.values[2],
                                                   PROJECTILE_TRACKING_SAMPLE,
                                                   PROJECTILE_NO_LISTENER,
                                                   PROJECTILE_SOUND_VOLUME);
                    object->trackingSoundTicks = 0;
                }
            }
        } else if (object->targetSearchTicks) {
            object->targetSearchTicks--;
            PROJECTILE_COPY(direction, object->velocity);
            PROJECTILE_NORMALIZE(direction);
            bestDistance = PROJECTILE_SEARCH_DISTANCE;
            for (i = 0; i < g_nCollisionRacerLimit; i++) {
                if (&g_adRacerPhysicsStates[i] == owner ||
                    g_adRacerPhysicsStates[i].transparency == PROJECTILE_INVISIBLE ||
                    g_adRacerPhysicsStates[i].finishMotionFlag) {
                    continue;
                }
                relative.values[0] =
                    g_adRacerPhysicsStates[i].position[0] - effect->position.values[0];
                relative.values[1] =
                    g_adRacerPhysicsStates[i].position[1] - effect->position.values[1];
                relative.values[2] =
                    g_adRacerPhysicsStates[i].position[2] - effect->position.values[2];
                dot = DotProduct3(&relative.values[0], &direction.values[0]);
                if (dot < PROJECTILE_SEARCH_FORWARD_LIMIT && dot > 0.0) {
                    if (dot < bestDistance) {
                        PROJECTILE_NORMALIZE(relative);
                        if (DotProduct3(&relative.values[0], &direction.values[0]) >
                            PROJECTILE_SEARCH_MIN_DOT) {
                            bestDistance = dot;
                            object->target = &g_adRacerPhysicsStates[i];
                            object->targetSearchTicks = PROJECTILE_TARGET_SEARCH_TICKS;
                        }
                    }
                }
            }
        } else if (contact.kind > 0) {
            if (object->impactDelay) {
                goto reduceDelay;
            }
            CreateAreaExplosionWithDebris(&effect->position.values[0],
                                          explosionDirection,
                                          object->excludedRacerMask,
                                          object->kind);
            object->kind = PROJECTILE_EXPIRED;
            object->lifetime = object->trailPointCount;
            skippedCollision = 1;
            ReleaseReusableLensFlare(object->lensFlareIndex);
        }
        break;
    case PROJECTILE_STRAIGHT_FIRST:
    case PROJECTILE_STRAIGHT_LAST:
        object->updateTrail = 1;
        if (contact.kind > 0) {
            if (object->impactDelay) {
                goto reduceDelay;
            }
            CreateAreaExplosionWithDebris(&effect->position.values[0],
                                          explosionDirection,
                                          object->excludedRacerMask,
                                          object->kind);
            object->kind = PROJECTILE_EXPIRED;
            object->lifetime = object->trailPointCount;
            skippedCollision = 1;
            ReleaseReusableLensFlare(object->lensFlareIndex);
        }
        break;
    case PROJECTILE_FORMATION_FIRST:
    case PROJECTILE_FORMATION_FIRST + 1:
    case PROJECTILE_FORMATION_FIRST + 2:
    case PROJECTILE_FORMATION_FIRST + 3:
    case PROJECTILE_FORMATION_LAST:
        if (contact.kind > 0) {
            if (object->impactDelay) {
                goto reduceDelay;
            }
            CreateAreaExplosionWithDebris(&effect->position.values[0],
                                          explosionDirection,
                                          object->excludedRacerMask,
                                          object->kind);
            object->kind = PROJECTILE_EXPIRED;
            object->lifetime = object->trailPointCount;
            skippedCollision = 1;
            object->formation->projectiles[object->formationIndex] = 0;
            formation = effect->formation;
            if (effect->soundHandle >= 0 && formation) {
                for (j = 0; j < PROJECTILE_FORMATION_COUNT; j++) {
                    sibling = formation->projectiles[j];
                    if (sibling && sibling != effect) {
                        oldHandle = sibling->soundHandle;
                        if (oldHandle == PROJECTILE_SOUND_NONE) {
                            SetSoundEffectUserData(
                                effect->soundHandle, (u32)(unsigned long)sibling, 0);
                            sibling->soundHandle = effect->soundHandle;
                            effect->soundHandle = oldHandle;
                            break;
                        }
                    }
                }
            }
            ReleaseReusableLensFlare(object->lensFlareIndex);
        }
        break;
    case PROJECTILE_EXPIRED:
        object->updateTrail = 1;
        skippedCollision = 1;
        break;
    }
    if (object->impactDelay) {
    reduceDelay:
        object->impactDelay--;
    }
    if (!skippedCollision) {
        radius = PROJECTILE_HIT_RADIUS;
        if (g_nFinishDetectionDisabled) {
            radius = PROJECTILE_ALT_HIT_RADIUS;
        }
        for (i = 0; i < g_nCollisionRacerLimit; i++) {
            if (&g_adRacerPhysicsStates[i] == object->owner) {
                continue;
            }
            relative.values[0] = g_adRacerPhysicsStates[i].position[0] - effect->position.values[0];
            relative.values[1] = g_adRacerPhysicsStates[i].position[1] - effect->position.values[1];
            relative.values[2] = g_adRacerPhysicsStates[i].position[2] - effect->position.values[2];
            if (PROJECTILE_LENGTH(relative) < radius) {
                CreateAreaExplosionWithDebris(&effect->position.values[0],
                                              explosionDirection,
                                              object->excludedRacerMask | (1 << i),
                                              object->kind);
                object->kind = PROJECTILE_EXPIRED;
                object->lifetime = object->trailPointCount;
                ReleaseReusableLensFlare(object->lensFlareIndex);
                if (object->formation) {
                    object->formation->projectiles[object->formationIndex] = 0;
                    formation = effect->formation;
                    if (effect->soundHandle >= 0 && formation) {
                        for (j = 0; j < PROJECTILE_FORMATION_COUNT; j++) {
                            sibling = formation->projectiles[j];
                            if (sibling && sibling != effect) {
                                oldHandle = sibling->soundHandle;
                                if (oldHandle == PROJECTILE_SOUND_NONE) {
                                    SetSoundEffectUserData(
                                        effect->soundHandle, (u32)(unsigned long)sibling, 0);
                                    sibling->soundHandle = effect->soundHandle;
                                    effect->soundHandle = oldHandle;
                                    break;
                                }
                            }
                        }
                    }
                }
                break;
            }
        }
    }
    if (object->lifetime) {
        object->lifetime--;
    } else if (object->kind == PROJECTILE_EXPIRED) {
        if (effect->soundHandle >= 0) {
            ClearSoundEffectUserData(effect->soundHandle);
            effect->soundHandle = PROJECTILE_SOUND_NONE;
        }
        g_nCombatEffectRemovalRequested = 1;
    } else {
        CreateAreaExplosionWithDebris(&effect->position.values[0],
                                      explosionDirection,
                                      object->excludedRacerMask,
                                      object->kind);
        object->kind = PROJECTILE_EXPIRED;
        object->lifetime = object->trailPointCount;
        ReleaseReusableLensFlare(object->lensFlareIndex);
        if (object->formation) {
            object->formation->projectiles[object->formationIndex] = 0;
            formation = effect->formation;
            if (effect->soundHandle >= 0 && formation) {
                for (j = 0; j < PROJECTILE_FORMATION_COUNT; j++) {
                    sibling = formation->projectiles[j];
                    if (sibling && sibling != effect) {
                        oldHandle = sibling->soundHandle;
                        if (oldHandle == PROJECTILE_SOUND_NONE) {
                            SetSoundEffectUserData(
                                effect->soundHandle, (u32)(unsigned long)sibling, 0);
                            sibling->soundHandle = effect->soundHandle;
                            effect->soundHandle = oldHandle;
                            break;
                        }
                    }
                }
            }
        }
    }
    if (object->updateTrail && object->kind != PROJECTILE_TRAIL_DISABLED) {
        object->trailWriteIndex++;
        if (object->trailWriteIndex >= object->trailPointCount) {
            object->trailWriteIndex = 0;
        }
        index = object->trailWriteIndex;
        object->trailPositions[index].values[0] = effect->position.values[0];
        object->trailPositions[index].values[1] = effect->position.values[1];
        object->trailPositions[index].values[2] = effect->position.values[2];
        CrossProductWithXAxisFallback(
            &object->trailUp.values[0], &object->velocity.values[0], &side.values[0]);
        CrossProductWithXAxisFallback(
            &object->velocity.values[0], &side.values[0], &object->trailUp.values[0]);
        PROJECTILE_NORMALIZE(side);
        PROJECTILE_NORMALIZE(object->trailUp);
        PROJECTILE_COPY(direction, object->velocity);
        PROJECTILE_NORMALIZE(direction);
        angle = object->trailAngle;
        for (i = 0; i < PROJECTILE_TRAIL_SIDES; i++) {
            sine = sins((u16)angle);
            cosine = coss((u16)angle);
            direction.values[0] = (side.values[0] * cosine + object->trailUp.values[0] * sine) *
                                  PROJECTILE_TRIG_SCALE;
            direction.values[1] = (side.values[1] * cosine + object->trailUp.values[1] * sine) *
                                  PROJECTILE_TRIG_SCALE;
            direction.values[2] = (side.values[2] * cosine + object->trailUp.values[2] * sine) *
                                  PROJECTILE_TRIG_SCALE;
            PROJECTILE_NORMALIZE(direction);
            object->trailNormals[i][index][0] = direction.values[0] * PROJECTILE_NORMAL_SCALE;
            object->trailNormals[i][index][1] = direction.values[1] * PROJECTILE_NORMAL_SCALE;
            object->trailNormals[i][index][2] = direction.values[2] * PROJECTILE_NORMAL_SCALE;
            angle += PROJECTILE_ANGLE_THIRD_TURN;
            angle &= PROJECTILE_ANGLE_MASK;
        }
        angle = GenerateBoundedGameRandom(PROJECTILE_RANDOM_DIRECTIONS)
                << PROJECTILE_RANDOM_ANGLE_SHIFT;
        sine = sins((u16)angle & PROJECTILE_RANDOM_ANGLE_MASK);
        cosine = coss((u16)angle & PROJECTILE_RANDOM_ANGLE_MASK);
        object->trailPositions[index].values[0] +=
            side.values[0] * cosine * PROJECTILE_TRAIL_JITTER;
        object->trailPositions[index].values[1] +=
            ((f64)(side.values[1] * cosine) + (f64)sine) * PROJECTILE_TRAIL_JITTER;
        object->trailPositions[index].values[2] +=
            side.values[2] * cosine * PROJECTILE_TRAIL_JITTER;
        object->trailAngle += object->trailAngleStep;
    }
    if (!g_nCombatEffectRemovalRequested && effect->soundHandle == PROJECTILE_SOUND_PENDING) {
        UpdateObjectEngineSfx(effect);
    }
}
