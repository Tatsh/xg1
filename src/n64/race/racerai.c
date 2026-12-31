#include "n64/race/racerai.h"

/* A terminal successor is still reachable. Only a terminal current node ends the search. */
static __inline__ s32 NextAiNode(const TrackPathNodeCandidate *nodes, s32 index) {
    u16 link;

    if (nodes[index].branchLink == PATH_LINK_END) {
        return PATH_NODE_MISSING;
    }
    link = nodes[index + 1].branchLink;
    if (link == PATH_LINK_END) {
        return index + 1;
    }
    if (link & PATH_LINK_END) {
        index = link & PATH_LINK_INDEX_MASK;
    } else {
        index++;
    }
    return index;
}

void GenerateRacerAiInput(RacerPhysicsInput *input,
                          RacerPhysicsStateCandidate *racer,
                          const RacerPhysicsInputMapping *mapping) {
    f32 delta[3];
    f32 forward[3];
    TrackPathProbeCandidate probe;
    TrackPathProbeCandidate *path;
    f32 initialPosition[3];
    f32 targetDirection[3];
    s32 activeSample;
    f32 speed;
    RacerWeaponControllerCandidate *controller;
    TrackPathNodeCandidate *nodes;
    RacerPhysicsStateCandidate *front;
    RacerPhysicsStateCandidate *rear;
    RacerPhysicsStateCandidate *candidate;
    s32 currentNode;
    s32 nextNode;
    s32 followingNode;
    s32 nearestPickup;
    s32 index;
    s32 rearIndex;
    s32 frontIndex;
    s32 rearHuman;
    s32 frontHuman;
    s32 fireWeapon;
    s32 targetHuman;
    s32 difficulty;
    f32 sideOffset;
    f32 alignment;
    f32 distance;
    f32 lookAhead;
    f32 travelled;
    f32 upperSide;
    f32 lowerSide;
    f32 dot;
    f32 nearestDistance;
    f32 targetSideOffset;
    f32 steering;
    f32 centerOffset;

    nodes = g_pLevelRuntime->dataRoot->pathNodes;
    input->buttons = 0;
    activeSample = racer->trackProbe.path.activeSample;
    controller = racer->weaponController;
    path = &racer->trackProbe.path;
    sideOffset = path->sampleSideOffsets[activeSample];
    memcpy(forward, racer->forwardDirection, sizeof(forward));
    NormalizeVectorComponentsUnchecked(&forward[0], &forward[1], &forward[2]);
    probe.activeSample = path->activeSample;
    probe.nodeIndices[0] = path->nodeIndices[0];
    probe.nodeIndices[1] = path->nodeIndices[1];
    probe.sampleSegmentFractions[0] = path->sampleSegmentFractions[0];
    probe.sampleSegmentFractions[1] = path->sampleSegmentFractions[1];
    probe.sideWidths[1] = path->sideWidths[1];
    probe.sideWidths[0] = path->sideWidths[0];
    speed = __builtin_sqrtf(racer->frameDisplacement[0] * racer->frameDisplacement[0] +
                            racer->frameDisplacement[1] * racer->frameDisplacement[1] +
                            racer->frameDisplacement[2] * racer->frameDisplacement[2]);
    alignment = DotProduct3(forward, path->sampleDirections[activeSample]);
    memcpy(initialPosition, path->samplePositions[activeSample], sizeof(initialPosition));
    currentNode = path->nodeIndices[activeSample];
    lookAhead = speed * (alignment * g_flAiLookAheadSpeedScale);
    nextNode = NextAiNode(nodes, currentNode);
    followingNode = NextAiNode(nodes, nextNode);
    lookAhead += g_flAiLookAheadInitialDistance;
    memcpy(targetDirection, path->sampleLateralDirections[activeSample], sizeof(targetDirection));
    travelled = g_flAiLookAheadInitialDistance;
    do {
        if (nodes[nextNode].branchLink == PATH_LINK_END) {
            /* The current node is not advanced through the link. */
            nextNode = NextAiNode(nodes, nodes[currentNode].branchLink);
            followingNode = NextAiNode(nodes, nextNode);
        }
        if (nodes[followingNode].branchLink != followingNode &&
            !(nodes[followingNode].branchLink & PATH_LINK_END)) {
            if (CompareTrackPathAttributeWeights(
                    &nodes[followingNode], &nodes[nodes[followingNode].branchLink], racer) < 0.0f) {
                followingNode = nodes[followingNode].branchLink;
            }
        }
        RefreshTrackProbeFrameAtSavedFraction(
            &probe, &nodes[currentNode], &nodes[nextNode], &nodes[followingNode], activeSample);
        targetDirection[0] +=
            probe.sampleLateralDirections[activeSample][0] * (travelled / lookAhead);
        targetDirection[1] +=
            probe.sampleLateralDirections[activeSample][1] * (travelled / lookAhead);
        targetDirection[2] +=
            probe.sampleLateralDirections[activeSample][2] * (travelled / lookAhead);
        delta[0] = initialPosition[0] - probe.samplePositions[activeSample][0];
        delta[1] = initialPosition[1] - probe.samplePositions[activeSample][1];
        delta[2] = initialPosition[2] - probe.samplePositions[activeSample][2];
        travelled +=
            __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
        currentNode = nextNode;
        nextNode = followingNode;
        followingNode = NextAiNode(nodes, followingNode);
    } while (travelled < lookAhead);
    upperSide = probe.sideWidths[0] * 0.6;
    lowerSide = -probe.sideWidths[1] * 0.6;
    if (racer->nearbyPickupCount) {
        nearestPickup = 0;
        nearestDistance = racer->nearbyPickupDistances[0];
        for (index = 1; index < racer->nearbyPickupCount; index++) {
            if (racer->nearbyPickupDistances[index] < nearestDistance) {
                nearestPickup = index;
                nearestDistance = racer->nearbyPickupDistances[index];
            }
        }
        targetSideOffset = racer->nearbyPickups[nearestPickup]->trackSideOffset;
        if (lowerSide < targetSideOffset) {
            if (targetSideOffset < upperSide) {
                upperSide = targetSideOffset;
                lowerSide = targetSideOffset;
            }
        }
    }
    index = g_nCollisionRacerLimit;
    do {
        index--;
        rearIndex = g_anLapProgressRacerOrder[(racer->trackProbe.lapProgressOrderIndex + index) %
                                              g_nCollisionRacerLimit];
        candidate = &g_adRacerPhysicsStates[rearIndex];
    } while (candidate->transparency && index > 0 && candidate->finishMotionFlag);
    rear = index ? candidate : 0;
    index = 0;
    /* Forward skipping tests the rear candidate's finish flag. */
    do {
        index++;
        frontIndex = g_anLapProgressRacerOrder[(racer->trackProbe.lapProgressOrderIndex + index) %
                                               g_nCollisionRacerLimit];
    } while (g_adRacerPhysicsStates[frontIndex].transparency && index < g_nCollisionRacerLimit &&
             g_adRacerPhysicsStates[rearIndex].finishMotionFlag);
    rearHuman = rearIndex < g_nRaceLocalPlayerCount;
    frontHuman = frontIndex < g_nRaceLocalPlayerCount;
    if (index < g_nCollisionRacerLimit) {
        front = &g_adRacerPhysicsStates[frontIndex];
        delta[0] = racer->chassisEndpoints[0][0] - front->chassisEndpoints[0][0];
        delta[1] = racer->chassisEndpoints[0][1] - front->chassisEndpoints[0][1];
        delta[2] = racer->chassisEndpoints[0][2] - front->chassisEndpoints[0][2];
        distance = __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
        if (distance == 0.0f) {
            distance = 1.0f;
        }
        delta[0] /= distance;
        delta[1] /= distance;
        delta[2] /= distance;
        dot = DotProduct3(delta, forward);
        difficulty = g_nRaceDifficulty;
        switch (difficulty) {
        case 2:
            if (--racer->aiPrimaryFireDecisionFrames == 0) {
                racer->aiPrimaryFireDecisionFrames = GenerateBoundedGameRandom(120) + 60;
                if (!GenerateBoundedGameRandom(3)) {
                    racer->aiPrimaryFireEnabled = 1;
                } else {
                    racer->aiPrimaryFireEnabled = 0;
                }
            }
            if (!racer->aiPrimaryFireEnabled) {
                break;
            }
            if (g_adRacerPhysicsStates[frontIndex].controlMode == 1 &&
                GenerateBoundedGameRandom(100) < 80) {
                break;
            }
            goto checkPrimaryAim;
        case 1:
            if (--racer->aiPrimaryFireDecisionFrames == 0) {
                racer->aiPrimaryFireDecisionFrames = GenerateBoundedGameRandom(120) + 60;
                if (!GenerateBoundedGameRandom(2)) {
                    racer->aiPrimaryFireEnabled = difficulty;
                } else {
                    racer->aiPrimaryFireEnabled = 0;
                }
            }
            if (!racer->aiPrimaryFireEnabled || GenerateBoundedGameRandom(100) < 20) {
                break;
            }
        checkPrimaryAim:
            if (((dot < -0.99) & (distance < 2000.0f)) && distance > 200.0f &&
                racer->weaponEnergy > 0.0f) {
                input->buttons |= mapping->primaryFireMask;
            }
            break;
        }
        delta[0] = racer->velocity[0] - g_adRacerPhysicsStates[frontIndex].velocity[0];
        delta[1] = racer->velocity[1] - g_adRacerPhysicsStates[frontIndex].velocity[1];
        delta[2] = racer->velocity[2] - g_adRacerPhysicsStates[frontIndex].velocity[2];
        dot = DotProduct3(racer->forwardDirection, delta);
        if (dot < 1.0f) {
            dot = 1.0f;
        }
        if (distance / dot < 250.0f) {
            TrackPathProbeCandidate *frontPath;

            frontPath = &g_adRacerPhysicsStates[frontIndex].trackProbe.path;
            index = frontPath->activeSample;
            switch (racer->trackProbe.aiPassSide) {
            case 0:
                if (frontPath->sampleSideOffsets[index] < path->sampleSideOffsets[activeSample]) {
                    lowerSide = frontPath->sampleSideOffsets[index] + 150.0f;
                    racer->trackProbe.aiPassSide = -1;
                } else {
                    upperSide = frontPath->sampleSideOffsets[index] - 150.0f;
                    racer->trackProbe.aiPassSide = 1;
                }
                break;
            case -1:
                if (frontPath->sampleSideOffsets[index] < upperSide * 0.5) {
                    lowerSide = frontPath->sampleSideOffsets[index] + 150.0f;
                } else {
                    racer->trackProbe.aiPassSide = 1;
                    upperSide = frontPath->sampleSideOffsets[index] - 150.0f;
                }
                break;
            case 1:
                if (lowerSide * 0.5 < frontPath->sampleSideOffsets[index]) {
                    upperSide = frontPath->sampleSideOffsets[index] - 150.0f;
                } else {
                    racer->trackProbe.aiPassSide = -1;
                    lowerSide = frontPath->sampleSideOffsets[index] + 150.0f;
                }
                break;
            }
        } else {
            racer->trackProbe.aiPassSide = 0;
        }
    } else {
        racer->trackProbe.aiPassSide = 0;
        front = 0;
    }
    NormalizeVectorComponentsUnchecked(
        &targetDirection[0], &targetDirection[1], &targetDirection[2]);
    fireWeapon = 0;
    targetHuman = 0;
    if (racer->aiWeaponDelayFrames) {
        racer->aiWeaponDelayFrames--;
    } else {
        switch (racer->nWeaponCode) {
        case 61:
            racer->aiWeaponCooldownFrames = 0;
            break;
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            if (racer->aiWeaponCooldownFrames) {
                racer->aiWeaponCooldownFrames--;
                break;
            }
            if (!front) {
                break;
            }
            delta[0] = front->position[0] - racer->position[0];
            delta[1] = front->position[1] - racer->position[1];
            delta[2] = front->position[2] - racer->position[2];
            distance =
                __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            targetHuman = frontHuman;
            if ((distance < alignment * 4000.0f) & (distance > 0.0f)) {
                delta[0] += front->weaponAimDirection[0] * distance * 0.006666666666666667;
                delta[1] += front->weaponAimDirection[1] * distance * 0.006666666666666667;
                delta[2] += front->weaponAimDirection[2] * distance * 0.006666666666666667;
                distance += distance * 0.006666666666666667;
                dot = DotProduct3(delta, racer->weaponAimDirection) / distance;
                if (dot > 0.99) {
                    fireWeapon = 1;
                    racer->aiWeaponCooldownFrames = 120;
                }
            }
            break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            if (racer->aiWeaponCooldownFrames) {
                racer->aiWeaponCooldownFrames--;
                break;
            }
            if (!front) {
                break;
            }
            delta[0] = front->position[0] - racer->position[0];
            delta[1] = front->position[1] - racer->position[1];
            delta[2] = front->position[2] - racer->position[2];
            distance =
                __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            targetHuman = frontHuman;
            if ((distance < 4000.0f) & (distance > 1000.0f)) {
                fireWeapon = 1;
                racer->aiWeaponCooldownFrames = 120;
            }
            break;
        case 5:
        case 6:
            if (!front) {
                break;
            }
            delta[0] = front->position[0] - racer->position[0];
            delta[1] = front->position[1] - racer->position[1];
            delta[2] = front->position[2] - racer->position[2];
            distance =
                __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            targetHuman = frontHuman;
            if ((distance < 2000.0f) & (distance > 500.0f)) {
                if (DotProduct3(racer->trackProbe.path
                                    .sampleDirections[racer->trackProbe.path.activeSample],
                                front->trackProbe.path
                                    .sampleDirections[racer->trackProbe.path.activeSample]) > 0.9) {
                    fireWeapon = 1;
                }
            }
            break;
        case 22:
        case 23:
        case 24:
        case 25:
            if (!front) {
                break;
            }
            delta[0] = front->position[0] - racer->position[0];
            delta[1] = front->position[1] - racer->position[1];
            delta[2] = front->position[2] - racer->position[2];
            distance =
                __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            targetHuman = frontHuman;
            if ((distance < 1000.0f) & (distance > 500.0f)) {
                if (DotProduct3(racer->trackProbe.path
                                    .sampleDirections[racer->trackProbe.path.activeSample],
                                front->trackProbe.path
                                    .sampleDirections[racer->trackProbe.path.activeSample]) >
                    0.999) {
                    fireWeapon = 1;
                }
            }
            break;
        case 4:
            if (front) {
                delta[0] = front->position[0] - racer->position[0];
                delta[1] = front->position[1] - racer->position[1];
                delta[2] = front->position[2] - racer->position[2];
                distance = __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] +
                                           delta[2] * delta[2]);
                if ((distance < 1000.0f) & (distance > 0.0f)) {
                    NormalizeVectorComponentsUnchecked(&delta[0], &delta[1], &delta[2]);
                    dot = DotProduct3(delta, racer->weaponAimDirection);
                    if (dot < 0.6 && dot > -0.6) {
                        fireWeapon = 1;
                        targetHuman = frontHuman;
                    }
                }
            }
            if (!rear) {
                break;
            }
            delta[0] = rear->position[0] - racer->position[0];
            delta[1] = rear->position[1] - racer->position[1];
            delta[2] = rear->position[2] - racer->position[2];
            distance =
                __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            targetHuman = rearHuman;
            if ((distance < 1000.0f) & (distance > 0.0f)) {
                NormalizeVectorComponentsUnchecked(&delta[0], &delta[1], &delta[2]);
                dot = DotProduct3(delta, racer->weaponAimDirection);
                if (dot < 0.6 && dot > -0.6) {
                    fireWeapon = 1;
                }
            }
            break;
        case 26:
            if (front) {
                delta[0] = front->position[0] - racer->position[0];
                delta[1] = front->position[1] - racer->position[1];
                delta[2] = front->position[2] - racer->position[2];
                distance = __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] +
                                           delta[2] * delta[2]);
                if ((distance < 1000.0f) & (distance > 0.0f)) {
                    NormalizeVectorComponentsUnchecked(&delta[0], &delta[1], &delta[2]);
                    dot = DotProduct3(delta, racer->weaponAimDirection);
                    if (dot < 0.6 && dot > -0.6) {
                        fireWeapon = 1;
                        targetHuman = frontHuman;
                    }
                }
            }
            if (!rear) {
                break;
            }
            delta[0] = rear->position[0] - racer->position[0];
            delta[1] = rear->position[1] - racer->position[1];
            delta[2] = rear->position[2] - racer->position[2];
            distance =
                __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            targetHuman = rearHuman;
            if ((distance < 500.0f) & (distance > 0.0f)) {
                NormalizeVectorComponentsUnchecked(&delta[0], &delta[1], &delta[2]);
                dot = DotProduct3(delta, racer->weaponAimDirection);
                if (dot < 0.6 && dot > -0.6) {
                    fireWeapon = 1;
                }
            }
            break;
        case 30:
            if (!rear) {
                break;
            }
            delta[0] = rear->position[0] - racer->position[0];
            delta[1] = rear->position[1] - racer->position[1];
            delta[2] = rear->position[2] - racer->position[2];
            distance =
                __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            targetHuman = rearHuman;
            if ((distance < 2000.0f) & (distance > 0.0f)) {
                fireWeapon = 1;
            }
            break;
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            if (!rear) {
                break;
            }
            delta[0] = rear->position[0] - racer->position[0];
            delta[1] = rear->position[1] - racer->position[1];
            delta[2] = rear->position[2] - racer->position[2];
            distance =
                __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            targetHuman = rearHuman;
            if ((distance < 5000.0f) & (distance > 500.0f)) {
                dot = DotProduct3(delta, racer->weaponAimDirection) / distance;
                if (dot < -0.99) {
                    fireWeapon = 1;
                }
            }
            break;
        case 0:
        case 1:
            if (!rear) {
                break;
            }
            delta[0] = rear->position[0] - racer->position[0];
            delta[1] = rear->position[1] - racer->position[1];
            delta[2] = rear->position[2] - racer->position[2];
            distance =
                __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            targetHuman = rearHuman;
            if ((distance < 5000.0f) & (distance > 1000.0f)) {
                fireWeapon = 1;
            }
            break;
        case 2:
            if (!rear) {
                break;
            }
            delta[0] = rear->position[0] - racer->position[0];
            delta[1] = rear->position[1] - racer->position[1];
            delta[2] = rear->position[2] - racer->position[2];
            distance =
                __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            targetHuman = rearHuman;
            if ((distance < 900.0f) & (distance > 0.0f)) {
                dot = DotProduct3(delta, racer->weaponAimDirection) / distance;
                if (dot < -0.99) {
                    fireWeapon = 1;
                }
            }
            break;
        case 32:
            break;
        default:
            if (!(g_nSimulationTick & 127)) {
                fireWeapon = 1;
            }
            break;
        }
    }
    if (fireWeapon) {
        if (targetHuman) {
            if (GenerateBoundedGameRandom(256) >=
                g_pRacerNeighborResponse->aiFireSuppressionChance) {
                input->buttons |= mapping->weaponFireMask;
            } else {
                racer->aiWeaponDelayFrames = g_pRacerNeighborResponse->aiFireDelayFrames;
            }
        } else {
            input->buttons |= mapping->weaponFireMask;
        }
    }
    if ((controller->phase == 10) & (rear != 0)) {
        index = rear->trackProbe.path.activeSample;
        targetSideOffset = rear->trackProbe.path.sampleSideOffsets[index];
        if (lowerSide < targetSideOffset) {
            if (targetSideOffset < upperSide) {
                upperSide = targetSideOffset;
                lowerSide = targetSideOffset;
            }
        }
    }
    dot = DotProduct3(forward, targetDirection);
    if (dot > -0.1) {
        if (dot < 0.1 && racer->trackProbe.racePosition != 1 && g_nRacerMovementMode) {
            s32 progressGap;

            index = g_anLapProgressRacerOrder[(racer->trackProbe.lapProgressOrderIndex + 1) %
                                              g_nCollisionRacerLimit];
            progressGap = (g_adRacerPhysicsStates[index].trackProbe.path.progress & 65535) -
                          (racer->trackProbe.path.progress & 65535);
            if (progressGap < 0) {
                progressGap += 65536;
            }
            if (progressGap > 2000 && racer->availableBoostCharges && racer->boostStrength < 0.1) {
                input->buttons |= mapping->boostButtonMask;
            }
        }
    }
    centerOffset = (upperSide + lowerSide) * 0.5f;
    if ((sideOffset < lowerSide) | (upperSide < sideOffset)) {
        steering = (sideOffset - centerOffset) * 0.01f + dot * 10.0f;
    } else {
        steering = (sideOffset - centerOffset) * 0.0002f + dot * 8.0f;
    }
    if (steering < -1.3 || steering > 1.3) {
        input->buttons |= mapping->secondaryActionMask;
    } else {
        input->buttons &= ~mapping->secondaryActionMask;
    }
    if (((steering > -3.0f) & (steering < 3.0f)) || speed < 50.0f) {
        if (g_nRacerMovementMode) {
            input->buttons |= mapping->speedControlMask;
        }
    } else {
        input->buttons |= mapping->forcedMovementButtonMask;
    }
    if (steering < -1.0f) {
        steering = -1.0f;
    }
    if (steering > 1.0f) {
        steering = 1.0f;
    }
    if (racer->screenFlashIntensity < 0.4 ||
        (racer->screenFlashColor[0] != 255 || racer->screenFlashColor[1] != 255 ||
         racer->screenFlashColor[2] != 255)) {
        input->stickX = -steering * 70.0f;
    }
}
