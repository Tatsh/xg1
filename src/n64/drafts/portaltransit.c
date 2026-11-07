#include "common/libultra/include/memory.h"
#include "portal.h"
#include "weaponprojectile.h"

void UpdatePortalTransitState(PortalTransitState *state,
                              PortalTransitState *paired,
                              f32 position[3]) {
    f32 delta[3];
    f32 *side, *up, *center, *forward;
    RacerPhysicsStateCandidate *owner;
    RacerPhysicsStateCandidate *racer;
    RacerWeaponProjectileCandidate *projectile;
    f32 halfWidth, halfHeight;
    f32 lateralOffset, verticalOffset;
    f32 speed;
    f64 planeDistance;
    s32 oldProgress;
    s32 racerIndex, pointIndex, trailSide;

    owner = state->racer;
    switch (state->kind) {
    case PORTAL_TELEPORT_SOURCE:
    case PORTAL_TRACK_SOURCE:
    case PORTAL_RECOVERY_DESTINATION:
        switch (state->phase) {
        case PORTAL_OPENING:
        case PORTAL_OPENING_FOR_RECOVERY:
            state->openingWeight += PORTAL_OPENING_STEP;
            if (state->openingWeight >= PORTAL_OPENING_FULL) {
                if (state->kind == PORTAL_RECOVERY_DESTINATION) {
                    state->phase = PORTAL_WAITING_FOR_RECOVERY;
                } else {
                    state->phase = PORTAL_WAITING_FOR_RETURN;
                }
                state->openingWeight = PORTAL_OPENING_FULL;
            }
            break;
        case PORTAL_WAITING_FOR_RETURN:
            if (state->remainingTicks) {
                --state->remainingTicks;
            }
            if (owner->storedPortalProgress != PORTAL_RETURN_DISABLED || !state->remainingTicks) {
                if (state->remainingTicks) {
                    owner->storedPortalProgress = PORTAL_RETURN_DISABLED;
                } else {
                    owner->storedPortalProgress = PORTAL_RETURN_EXPIRED;
                }
                state->phase = PORTAL_READY;
                state->remainingTicks = PORTAL_LIFETIME_TICKS;
                paired->path = owner->trackProbe.path;
                paired->widthScale =
                    (paired->path.sideWidths[0] + paired->path.sideWidths[1]) * PORTAL_WIDTH_SCALE;
                paired->phase = PORTAL_OPENING;
                paired->remainingTicks = PORTAL_LIFETIME_TICKS;
                paired->openingWeight = 0;
            }
            break;
        case PORTAL_CLOSING:
            state->openingWeight -= PORTAL_OPENING_STEP;
            if (state->openingWeight <= 0.0f) {
                state->openingWeight = 0;
                state->remainingTicks = 0;
            }
            /* Fall through. */
        case PORTAL_READY:
            if (!state->remainingTicks || !--state->remainingTicks) {
                g_nCombatEffectRemovalRequested = 1;
            }
            break;
        case PORTAL_ACTIVE:
        case PORTAL_WAITING_FOR_RECOVERY:
            --state->remainingTicks;
            break;
        }
        state->textureScroll -= PORTAL_TEXTURE_SCROLL_STEP;
        break;
    case PORTAL_TELEPORT_DESTINATION:
    case PORTAL_TRACK_DESTINATION:
    case PORTAL_RECOVERY_SOURCE:
        switch (state->phase) {
        case PORTAL_OPENING:
        case PORTAL_OPENING_FOR_RECOVERY:
            state->openingWeight += PORTAL_OPENING_STEP;
            if (state->openingWeight >= PORTAL_OPENING_FULL) {
                state->phase = PORTAL_READY;
                state->openingWeight = PORTAL_OPENING_FULL;
            }
            break;
        case PORTAL_READY:
        case PORTAL_ACTIVE:
            side = state->path.sampleLateralDirections[state->path.activeSample];
            up = state->path.sampleUpVectors[state->path.activeSample];
            center = state->path.samplePositions[state->path.activeSample];
            forward = state->path.sampleDirections[state->path.activeSample];
            if (state->kind == PORTAL_TELEPORT_DESTINATION) {
                halfWidth = state->widthScale * PORTAL_HALF_WIDTH_SCALE;
                halfHeight = PORTAL_TELEPORT_HALF_HEIGHT;
            } else {
                halfWidth = state->widthScale * PORTAL_HALF_WIDTH_SCALE;
                halfHeight = PORTAL_OTHER_HALF_HEIGHT;
            }
            for (racerIndex = 0; racerIndex < g_nCollisionRacerLimit; ++racerIndex) {
                racer = &g_adRacerPhysicsStates[racerIndex];
                if (state->kind == PORTAL_RECOVERY_SOURCE) {
                    if (state->racer != racer) {
                        continue;
                    }
                } else if (state->racer == racer) {
                    continue;
                }
                if (racer->finishMotionFlag) {
                    continue;
                }
                delta[0] = racer->position[0] - center[0];
                delta[1] = racer->position[1] - center[1];
                delta[2] = racer->position[2] - center[2];
                lateralOffset = DotProduct3(delta, side);
                if (!((lateralOffset > -halfWidth) & (lateralOffset < halfWidth))) {
                    continue;
                }
                verticalOffset = DotProduct3(delta, up);
                if (verticalOffset > halfHeight || !(-halfHeight < verticalOffset)) {
                    continue;
                }
                delta[0] = side[0] * lateralOffset + up[0] * verticalOffset + center[0];
                delta[1] = side[1] * lateralOffset + up[1] * verticalOffset + center[1];
                delta[2] = side[2] * lateralOffset + up[2] * verticalOffset + center[2];
                delta[0] = racer->position[0] - delta[0];
                delta[1] = racer->position[1] - delta[1];
                delta[2] = racer->position[2] - delta[2];
                planeDistance = DotProduct3(delta, forward);
                if (!(planeDistance >= 0.0 && planeDistance < PORTAL_RACER_ENTRY_DEPTH)) {
                    continue;
                }
                PlayRacerSpatialSound(racer, PORTAL_TRANSIT_SOUND);
                lateralOffset /= state->widthScale;
                lateralOffset *= paired->widthScale;
                if (state->kind == PORTAL_RECOVERY_SOURCE) {
                    speed = 0;
                    racer->recoveryState = PORTAL_RECOVERY_COMPLETE;
                    state->path.sampleSideOffsets[0] = 0;
                } else {
                    speed = sqrtf(racer->frameDisplacement[0] * racer->frameDisplacement[0] +
                                  racer->frameDisplacement[1] * racer->frameDisplacement[1] +
                                  racer->frameDisplacement[2] * racer->frameDisplacement[2]);
                }
                racer->lighting = paired->lighting;
                memcpy(racer->gravity.unrecoveredLightingTail,
                       paired->gravity.unrecoveredLightingTail,
                       sizeof(racer->gravity.unrecoveredLightingTail));
                memcpy(racer->gravity.acceleration,
                       paired->gravity.acceleration,
                       sizeof(racer->gravity.acceleration));
                oldProgress = racer->trackProbe.path.progress;
                racer->trackProbe.path = paired->path;
                if (state->phase == PORTAL_READY) {
                    racer->trackProbe.path.progress =
                        oldProgress - (state->path.progress - paired->path.progress);
                } else {
                    racer->trackProbe.path.progress = (oldProgress & PORTAL_PROGRESS_HIGH_MASK) |
                                                      (u16)racer->trackProbe.path.progress;
                }
                up = paired->path.sampleUpVectors[paired->path.activeSample];
                center = paired->path.samplePositions[paired->path.activeSample];
                forward = paired->path.sampleDirections[paired->path.activeSample];
                side = paired->path.sampleLateralDirections[paired->path.activeSample];
                delta[0] = up[0];
                delta[1] = up[1];
                delta[2] = up[2];
                NormalizeVectorComponentsUnchecked(&delta[0], &delta[1], &delta[2]);
                racer->chassisEndpoints[1][0] =
                    center[0] - delta[0] * PORTAL_RACER_EXIT_UP_OFFSET + side[0] * lateralOffset;
                racer->chassisEndpoints[1][1] =
                    center[1] - delta[1] * PORTAL_RACER_EXIT_UP_OFFSET + side[1] * lateralOffset;
                racer->chassisEndpoints[1][2] =
                    center[2] - delta[2] * PORTAL_RACER_EXIT_UP_OFFSET + side[2] * lateralOffset;
                racer->chassisEndpoints[0][0] =
                    racer->chassisEndpoints[1][0] + forward[0] * PORTAL_RACER_ENDPOINT_SEPARATION;
                racer->chassisEndpoints[0][1] =
                    racer->chassisEndpoints[1][1] + forward[1] * PORTAL_RACER_ENDPOINT_SEPARATION;
                racer->chassisEndpoints[0][2] =
                    racer->chassisEndpoints[1][2] + forward[2] * PORTAL_RACER_ENDPOINT_SEPARATION;
                racer->velocity[0] = forward[0] * speed;
                racer->velocity[1] = forward[1] * speed;
                racer->velocity[2] = forward[2] * speed;
                racer->forwardDirection[0] = forward[0];
                racer->forwardDirection[1] = forward[1];
                racer->forwardDirection[2] = forward[2];
                memcpy(racer->previousVelocity, racer->velocity, sizeof(racer->previousVelocity));
                memcpy(racer->lastFrontProbePosition,
                       racer->chassisEndpoints[0],
                       sizeof(racer->lastFrontProbePosition));
                memcpy(racer->lastRearProbePosition,
                       racer->chassisEndpoints[1],
                       sizeof(racer->lastRearProbePosition));
                memcpy(racer->secondaryChassisPoints[0],
                       racer->chassisEndpoints[0],
                       sizeof(racer->secondaryChassisPoints[0]));
                memcpy(racer->secondaryPointVelocities[0],
                       racer->velocity,
                       sizeof(racer->secondaryPointVelocities[0]));
                memcpy(racer->secondaryChassisPoints[1],
                       racer->chassisEndpoints[1],
                       sizeof(racer->secondaryChassisPoints[1]));
                memcpy(racer->secondaryPointVelocities[1],
                       racer->previousVelocity,
                       sizeof(racer->secondaryPointVelocities[1]));
                racer->position[0] =
                    racer->chassisEndpoints[1][0] +
                    (racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0]) *
                        PORTAL_MIDPOINT_WEIGHT;
                racer->position[1] =
                    racer->chassisEndpoints[1][1] +
                    (racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1]) *
                        PORTAL_MIDPOINT_WEIGHT;
                racer->position[2] =
                    racer->chassisEndpoints[1][2] +
                    (racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2]) *
                        PORTAL_MIDPOINT_WEIGHT;
                racer->finishMovementFlag = 1;
                if (racer->camera) {
                    UpdateRacerFollowCamera(racer->camera, 1);
                }
                if (state->kind == PORTAL_TRACK_DESTINATION) {
                    SetRacerScreenFlash((RacerState *)racer, 1.0f, 1.0f, PORTAL_FLASH_TRACK);
                    break;
                }
                if (state->kind == PORTAL_RECOVERY_SOURCE) {
                    SetRacerScreenFlash((RacerState *)racer, 1.0f, 1.0f, PORTAL_FLASH_RECOVERY);
                } else {
                    SetRacerScreenFlash((RacerState *)racer, 1.0f, 1.0f, PORTAL_FLASH_TELEPORT);
                }
                state->phase = PORTAL_CLOSING;
                state->remainingTicks = PORTAL_CLOSE_TICKS;
                paired->phase = PORTAL_CLOSING;
                paired->remainingTicks = PORTAL_CLOSE_TICKS;
                break;
            }
            if (state->remainingTicks && state->kind != PORTAL_RECOVERY_SOURCE) {
                projectile = g_pActiveCombatEffects;
                side = state->path.sampleLateralDirections[state->path.activeSample];
                up = state->path.sampleUpVectors[state->path.activeSample];
                center = state->path.samplePositions[state->path.activeSample];
                while (projectile) {
                    if (projectile->poolKind >= PROJECTILE_STRAIGHT_FIRST &&
                        projectile->poolKind <= PROJECTILE_TRACK_IMPACT_LAST) {
                        delta[0] = projectile->position.values[0] - center[0];
                        delta[1] = projectile->position.values[1] - center[1];
                        delta[2] = projectile->position.values[2] - center[2];
                        lateralOffset = DotProduct3(delta, side);
                        if ((lateralOffset > -halfWidth) & (lateralOffset < halfWidth)) {
                            verticalOffset = DotProduct3(delta, up);
                            if (verticalOffset <= halfHeight && verticalOffset > -halfHeight) {
                                delta[0] =
                                    side[0] * lateralOffset + up[0] * verticalOffset + center[0];
                                delta[1] =
                                    side[1] * lateralOffset + up[1] * verticalOffset + center[1];
                                delta[2] =
                                    side[2] * lateralOffset + up[2] * verticalOffset + center[2];
                                delta[0] = projectile->position.values[0] - delta[0];
                                delta[1] = projectile->position.values[1] - delta[1];
                                delta[2] = projectile->position.values[2] - delta[2];
                                planeDistance = DotProduct3(delta, forward);
                                if (planeDistance >= 0.0 &&
                                    planeDistance < PORTAL_PROJECTILE_ENTRY_DEPTH) {
                                    projectile->activePathSample = paired->path.activeSample;
                                    projectile->pathNodes[0] = paired->path.nodeIndices[0];
                                    projectile->pathNodes[1] = paired->path.nodeIndices[1];
                                    lateralOffset /= state->widthScale;
                                    lateralOffset *= paired->widthScale;
                                    up = paired->path.sampleUpVectors[paired->path.activeSample];
                                    center =
                                        paired->path.samplePositions[paired->path.activeSample];
                                    forward =
                                        paired->path.sampleDirections[paired->path.activeSample];
                                    side = paired->path
                                               .sampleLateralDirections[paired->path.activeSample];
                                    delta[0] = up[0];
                                    delta[1] = up[1];
                                    delta[2] = up[2];
                                    NormalizeVectorComponentsUnchecked(
                                        &delta[0], &delta[1], &delta[2]);
                                    projectile->position.values[0] =
                                        center[0] - delta[0] * PORTAL_PROJECTILE_EXIT_UP_OFFSET +
                                        side[0] * lateralOffset;
                                    projectile->position.values[1] =
                                        center[1] - delta[1] * PORTAL_PROJECTILE_EXIT_UP_OFFSET +
                                        side[1] * lateralOffset;
                                    projectile->position.values[2] =
                                        center[2] - delta[2] * PORTAL_PROJECTILE_EXIT_UP_OFFSET +
                                        side[2] * lateralOffset;
                                    projectile->velocity.values[0] =
                                        forward[0] * PORTAL_PROJECTILE_EXIT_SPEED;
                                    projectile->velocity.values[1] =
                                        forward[1] * PORTAL_PROJECTILE_EXIT_SPEED;
                                    projectile->velocity.values[2] =
                                        forward[2] * PORTAL_PROJECTILE_EXIT_SPEED;
                                    for (pointIndex = 0;
                                         pointIndex < PROJECTILE_TRAIL_POINT_CAPACITY;
                                         ++pointIndex) {
                                        projectile->trailPositions[pointIndex].values[0] =
                                            center[0];
                                        projectile->trailPositions[pointIndex].values[1] =
                                            center[1];
                                        projectile->trailPositions[pointIndex].values[2] =
                                            center[2];
                                        for (trailSide = 0; trailSide < PROJECTILE_TRAIL_SIDES;
                                             ++trailSide) {
                                            projectile->trailNormals[trailSide][pointIndex][0] = 0;
                                            projectile->trailNormals[trailSide][pointIndex][1] = 0;
                                            projectile->trailNormals[trailSide][pointIndex][2] = 0;
                                        }
                                    }
                                    if (state->phase == PORTAL_READY) {
                                        state->phase = PORTAL_CLOSING;
                                        state->remainingTicks = PORTAL_CLOSE_TICKS;
                                        paired->phase = PORTAL_CLOSING;
                                        paired->remainingTicks = PORTAL_CLOSE_TICKS;
                                    } else {
                                        side =
                                            state->path
                                                .sampleLateralDirections[state->path.activeSample];
                                    }
                                }
                            }
                        }
                    }
                    projectile = projectile->next;
                }
            }
            if (state->phase == PORTAL_READY) {
                if (!state->remainingTicks || !--state->remainingTicks) {
                    g_nCombatEffectRemovalRequested = 1;
                }
            }
            state->textureScroll += PORTAL_TEXTURE_SCROLL_STEP;
            break;
        case PORTAL_CLOSING:
            state->openingWeight -= PORTAL_OPENING_STEP;
            if (state->openingWeight <= 0.0f) {
                state->openingWeight = 0;
                state->remainingTicks = 0;
            }
            if (!state->remainingTicks || !--state->remainingTicks) {
                g_nCombatEffectRemovalRequested = 1;
            }
            state->textureScroll += PORTAL_TEXTURE_SCROLL_STEP;
            break;
        }
        break;
    }
    if (g_nCombatEffectRemovalRequested) {
        if (state->soundHandle >= 0) {
            ClearSoundEffectUserData(state->soundHandle);
            state->soundHandle = PORTAL_SOUND_NONE;
        }
    } else if (state->kind != PORTAL_TRACK_SOURCE && state->phase != PORTAL_DORMANT) {
        UpdateObjectProxSfx(PORTAL_IDLE_SOUND, position, &state->soundHandle);
    }
}
