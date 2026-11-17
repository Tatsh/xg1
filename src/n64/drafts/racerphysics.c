#include "racerphysics.h"

#include "memory.h"

/*
 * @ghidraAddress USA: 0x800a71a4
 * @stub
 * First complete draft. Layouts and contact-kind meanings remain incomplete.
 */
void UpdateRacerPhysicsAndControl(RacerPhysicsInput *input,
                                  s32 racerIndex,
                                  s32 callerRacerIndex,
                                  u32 previousButtons,
                                  RacerPhysicsInputMapping *mapping) {
    RacerPhysicsStateCandidate *racer = &g_adRacerPhysicsStates[racerIndex];
    RacerPhysicsInput generatedInput;
    f32 speedChange;
    f32 direction[3];
    f32 response[3];
    f32 auxiliary[3];
    f32 gravityChange[3];
    f32 currentUp[3];
    u32 previousLapBits;
    s32 lapDelta;
    s32 lapIndex;
    s32 elapsed;
    s32 beatsRecord;
    s32 i;
    s32 j;
    f32 steering;
    u32 pressedButtons;
    f32 velocityLength;
    f32 proximityFactor;
    RacerPhysicsStateCandidate *other;
    f32 separationLength;
    f32 contactDistance;
    f32 collisionWeight;
    f32 volume;
    f32 proximity;
    s32 soundVolume;
    s32 progressGap;
    f32 otherSpeed;
    f32 currentSpeed;
    f32 chassisLength;
    f32 chassisProjection;
    f32 alignmentCorrection;
    f32 rearPreviousPosition[3];
    f32 correctionLength;
    f32 correctionProjection;
    f32 directionResponse;
    u32 contactKindMask;
    s32 movementEffectMode = RACER_MOVEMENT_EFFECT_NONE;
    f32 impactLength;
    f32 rumbleStrength;
    s32 rumbleRequest;
    f64 contactSoundVolume;
    f32 surfaceLateral[3];
    f32 surfaceUp[3];
    f32 bankingTarget[3];
    f32 steeringScale;
    f32 steeringAngle;
    f32 steeringCosine;
    f32 steeringSine;
    f32 headingProjection;
    f32 headingDeficit;
    f32 sideNudge;
    f32 longitudinalDrag;
    f32 lateralSpeed;
    f32 longitudinalSpeed;
    f32 negativeFrontPosition[3];
    f32 pitch;
    f64 frontGravityScale;
    f64 rearGravityScale;
    f64 speedResponse;
    f32 secondaryPreviousPosition[3];
    f32 secondaryHeight;
    f32 trackDistance;
    f32 effectRotation[4][4];
    f32 effectOrientation[4][4];
    f32 effectAngle;
    f32 effectSideOffset;

    (void)callerRacerIndex;
    generatedInput.buttons =
        (input->buttons & mapping->cameraCycleMask) | mapping->forcedMovementButtonMask;
    generatedInput.stickX = 0;
    generatedInput.stickY = 0;
    if (g_dwRacerInputOptions & 0x100) {
        input->buttons |= mapping->secondaryActionMask;
    }
    if (g_nRacerMovementMode == 0) {
        if (input->buttons & mapping->speedControlMask) {
            speedChange = INPUT_SPEED_TARGET - racer->forwardSpeed;
            if (speedChange < 0) {
                speedChange = 0;
            }
            if (speedChange > INPUT_SPEED_RISE_LIMIT) {
                speedChange = INPUT_SPEED_RISE_LIMIT;
            } else {
                speedChange = (f32)((f64)speedChange * INPUT_SPEED_RISE_FACTOR);
            }
            racer->forwardSpeed += speedChange;
        } else {
            speedChange = racer->forwardSpeed;
            if (speedChange < 0) {
                speedChange = 0;
            }
            if (speedChange > INPUT_SPEED_FALL_LIMIT) {
                speedChange = INPUT_SPEED_FALL_LIMIT;
            } else {
                speedChange = (f32)((f64)speedChange * INPUT_SPEED_FALL_FACTOR);
            }
            racer->forwardSpeed -= speedChange;
        }
        input = &generatedInput;
    } else {
        if (!racer->velocityInitialized) {
            if (racer->controlMode == 1) {
                racer->forwardSpeed = (s16)GenerateBoundedGameRandom(70) + 50;
            }
            if (racer->forwardSpeed < INITIAL_VELOCITY_SPEED_LIMIT) {
                racer->velocity[0] =
                    racer->forwardDirection[0] * racer->forwardSpeed * INITIAL_VELOCITY_SCALE;
                racer->velocity[1] =
                    racer->forwardDirection[1] * racer->forwardSpeed * INITIAL_VELOCITY_SCALE;
                racer->velocity[2] =
                    racer->forwardDirection[2] * racer->forwardSpeed * INITIAL_VELOCITY_SCALE;
                racer->previousVelocity[0] =
                    racer->forwardDirection[0] * racer->forwardSpeed * INITIAL_VELOCITY_SCALE;
                racer->previousVelocity[1] =
                    racer->forwardDirection[1] * racer->forwardSpeed * INITIAL_VELOCITY_SCALE;
                racer->previousVelocity[2] =
                    racer->forwardDirection[2] * racer->forwardSpeed * INITIAL_VELOCITY_SCALE;
            }
        }
        racer->velocityInitialized = 1;
    }
    if (racer->finishState) {
        if (racer->finishDriftFrames) {
            racer->chassisEndpoints[0][0] +=
                racer->finishDriftDirection[0] * racer->finishDriftSpeed;
            racer->chassisEndpoints[0][1] +=
                racer->finishDriftDirection[1] * racer->finishDriftSpeed;
            racer->chassisEndpoints[0][2] +=
                racer->finishDriftDirection[2] * racer->finishDriftSpeed;
            racer->chassisEndpoints[1][0] +=
                racer->finishDriftDirection[0] * racer->finishDriftSpeed;
            racer->chassisEndpoints[1][1] +=
                racer->finishDriftDirection[1] * racer->finishDriftSpeed;
            racer->chassisEndpoints[1][2] +=
                racer->finishDriftDirection[2] * racer->finishDriftSpeed;
            racer->secondaryChassisPoints[0][0] +=
                racer->finishDriftDirection[0] * racer->finishDriftSpeed;
            racer->secondaryChassisPoints[0][1] +=
                racer->finishDriftDirection[1] * racer->finishDriftSpeed;
            racer->secondaryChassisPoints[0][2] +=
                racer->finishDriftDirection[2] * racer->finishDriftSpeed;
            racer->secondaryChassisPoints[1][0] +=
                racer->finishDriftDirection[0] * racer->finishDriftSpeed;
            racer->secondaryChassisPoints[1][1] +=
                racer->finishDriftDirection[1] * racer->finishDriftSpeed;
            racer->secondaryChassisPoints[1][2] +=
                racer->finishDriftDirection[2] * racer->finishDriftSpeed;
            racer->position[0] += racer->finishDriftDirection[0] * racer->finishDriftSpeed;
            racer->position[1] += racer->finishDriftDirection[1] * racer->finishDriftSpeed;
            racer->position[2] += racer->finishDriftDirection[2] * racer->finishDriftSpeed;
            racer->finishDriftDirection[0] =
                (f32)((f64)racer->finishDriftDirection[0] -
                      (f64)racer->finishTurnAxis[0] * FINISH_DIRECTION_TURN_FACTOR);
            racer->finishDriftDirection[1] =
                (f32)((f64)racer->finishDriftDirection[1] -
                      (f64)racer->finishTurnAxis[1] * FINISH_DIRECTION_TURN_FACTOR);
            racer->finishDriftDirection[2] =
                (f32)((f64)racer->finishDriftDirection[2] -
                      (f64)racer->finishTurnAxis[2] * FINISH_DIRECTION_TURN_FACTOR);
            NormalizeVectorComponentsUnchecked(&racer->finishDriftDirection[0],
                                               &racer->finishDriftDirection[1],
                                               &racer->finishDriftDirection[2]);
            racer->finishDriftSpeed =
                (f32)((f64)racer->finishDriftSpeed +
                      (f64)(FINISH_DRIFT_TARGET - racer->finishDriftSpeed) * FINISH_DRIFT_RESPONSE);
            --racer->finishDriftFrames;
        }
        racer->finishMovementFlag = 1;
        racer->finishMotionFlag = 1;
        return;
    }
    negativeFrontPosition[0] = -racer->chassisEndpoints[0][0];
    negativeFrontPosition[1] = -racer->chassisEndpoints[0][1];
    negativeFrontPosition[2] = -racer->chassisEndpoints[0][2];
    gravityChange[0] = -racer->gravity.acceleration[0];
    gravityChange[1] = -racer->gravity.acceleration[1];
    gravityChange[2] = -racer->gravity.acceleration[2];
    previousLapBits = (u32)racer->trackProbe.path.progress & 0xffff0000u;
    ResolveTrackPathProbeBranches(&racer->trackProbe.path, racer->chassisEndpoints[0], currentUp);
    lapDelta = previousLapBits - ((u32)racer->trackProbe.path.progress & 0xffff0000u);
    if ((racer->trackProbe.path.progress >> 16) > g_nRaceLapCount && !racer->finishState &&
        !g_nFinishDetectionDisabled) {
        racer->finishState = 1;
        g_adRaceFinishRecords[g_nFinishRecordCount].racerIndex = racerIndex;
        g_adRaceFinishRecords[g_nFinishRecordCount].tick = g_nSimulationTick;
        ++g_nFinishRecordCount;
        racer->finishPosition = g_nFinishRecordCount;
        racer->cameraMode = 0;
        racer->finishLapTicks = g_nSimulationTick - racer->lastLapStartTick;
        racer->finishDriftDirection[0] =
            racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample][0];
        racer->finishDriftDirection[1] =
            racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample][1];
        racer->finishDriftDirection[2] =
            racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample][2];
        CrossProductWithXAxisFallback(
            racer->finishDriftDirection,
            racer->trackProbe.path.sampleLateralDirections[racer->trackProbe.path.activeSample],
            racer->finishTurnAxis);
        NormalizeVectorComponentsUnchecked(
            &racer->finishTurnAxis[0], &racer->finishTurnAxis[1], &racer->finishTurnAxis[2]);
        racer->finishDriftSpeed = __builtin_sqrtf(racer->velocity[0] * racer->velocity[0] +
                                                  racer->velocity[1] * racer->velocity[1] +
                                                  racer->velocity[2] * racer->velocity[2]);
        racer->finishDriftFrames = 480;
    }
    if (lapDelta > 0) {
        --racer->lapCrossingBalance;
    }
    if (lapDelta < 0) {
        ++racer->lapCrossingBalance;
        if (racer->lapCrossingBalance == 1) {
            if (racer->lastLapStartTick != -1 &&
                (racer->trackProbe.path.progress >> 16) <= g_nRaceLapCount + 1) {
                racer->lapNotificationFrames = 120;
                elapsed = g_nSimulationTick - racer->lastLapStartTick;
                racer->lastLapTicks = elapsed;
                racer->lapTicks[(racer->trackProbe.path.progress >> 16) - 2] = elapsed;
                if (racer->soundRacerIndex < g_nActiveRaceViewportCount) {
                    PlayRacerSpatialSound(racer, 15);
                }
                if ((racer->trackProbe.path.progress >> 16) == 2 &&
                    racer->trackProbe.racePosition >= 6) {
                    racer->raceEventFlags |= 0x20;
                } else if ((racer->trackProbe.path.progress >> 16) == 3 &&
                           racer->trackProbe.racePosition >= 6) {
                    racer->raceEventFlags |= 0x40;
                }
                if (g_sPhysicsRaceConfiguration.mode == 6 ||
                    g_sPhysicsRaceConfiguration.mode == 7 ||
                    g_sPhysicsRaceConfiguration.mode == 8 ||
                    g_sPhysicsRaceConfiguration.mode == 1) {
                    lapIndex = (racer->trackProbe.path.progress >> 16) - 2;
                    elapsed = racer->lapTicks[lapIndex];
                    beatsRecord = 0;
                    for (i = 0; i < 3; ++i) {
                        if (elapsed <
                            g_adPhysicsTrackRecords[g_sPhysicsRaceConfiguration.recordTrackIndex]
                                .lapRecords[i]
                                .ticks) {
                            beatsRecord = 1;
                        }
                    }
                    if (beatsRecord) {
                        for (i = 0; i < g_nRaceLocalPlayerCount; ++i) {
                            for (j = 0; j < 3; ++j) {
                                if (g_adRacerPhysicsStates[i].lapTicks[j] == -1 ||
                                    elapsed < g_adRacerPhysicsStates[i].lapTicks[j] ||
                                    (&g_adRacerPhysicsStates[i] == racer && j == lapIndex)) {
                                    continue;
                                }
                                beatsRecord = 0;
                                break;
                            }
                        }
                        if (beatsRecord) {
                            racer->recordNotificationFrames = 60;
                        }
                    }
                }
            }
            racer->lapCrossingBalance = 0;
            racer->lastLapStartTick = g_nSimulationTick;
            racer->weaponEnergy = LAP_WEAPON_ENERGY_RESET;
        }
    }
    memcpy(racer->gravity.acceleration, currentUp, sizeof(f32) * 3);
    currentUp[0] = -currentUp[0];
    currentUp[1] = -currentUp[1];
    currentUp[2] = -currentUp[2];
    NormalizeVectorComponentsUnchecked(&gravityChange[0], &gravityChange[1], &gravityChange[2]);
    NormalizeVectorComponentsUnchecked(&currentUp[0], &currentUp[1], &currentUp[2]);
    gravityChange[0] -= currentUp[0];
    gravityChange[1] -= currentUp[1];
    gravityChange[2] -= currentUp[2];
    g_dwLastRacerInputButtons = input->buttons;
    steering = input->stickX;
    pressedButtons = (input->buttons ^ previousButtons) & input->buttons;
    if (racer->steeringDisruption != 0) {
        steering *=
            STEERING_DISRUPTION_BASE -
            (racer->steeringDisruption + racer->steeringDisruption) * STEERING_DISRUPTION_SCALE;
        steering += (s16)GenerateBoundedGameRandom(100) - 50;
    }
    if (steering < STEERING_MINIMUM) {
        steering = STEERING_MINIMUM;
    }
    if (steering > STEERING_MAXIMUM) {
        steering = STEERING_MAXIMUM;
    }
    steering *= STEERING_NORMALIZATION_SCALE;
    if (racer->controlMode == 0) {
        steering = (f32)((f64)(steering * steering * steering) * STEERING_CURVE_WEIGHT +
                         (f64)steering * STEERING_CURVE_WEIGHT);
    }
    if (racer->inputEffectFrames) {
        --racer->inputEffectFrames;
    }
    if (pressedButtons & mapping->cameraCycleMask) {
        switch (racer->cameraMode) {
        case 0:
            racer->cameraMode = 3;
            break;
        case 1:
            racer->cameraMode = 0;
            if (racer->camera) {
                UpdateRacerFollowCamera(racer->camera, 1);
            }
            break;
        case 3:
            racer->cameraMode = 1;
            if (racer->camera) {
                UpdateRacerFollowCamera(racer->camera, 1);
            }
            break;
        }
    }
    memcpy(secondaryPreviousPosition, racer->chassisEndpoints[0], sizeof(f32) * 3);
    velocityLength = __builtin_sqrtf(racer->velocity[0] * racer->velocity[0] +
                                     racer->velocity[1] * racer->velocity[1] +
                                     racer->velocity[2] * racer->velocity[2]);
    racer->chassisEndpoints[0][0] += racer->velocity[0];
    racer->chassisEndpoints[0][1] += racer->velocity[1];
    racer->chassisEndpoints[0][2] += racer->velocity[2];
    proximityFactor = RACER_PROXIMITY_BASE;
    for (i = racerIndex + 1; i < g_nCollisionRacerLimit; ++i) {
        other = &g_adRacerPhysicsStates[i];
        if (other == racer) {
            continue;
        }
        direction[0] = racer->position[0] - other->position[0];
        direction[1] = racer->position[1] - other->position[1];
        direction[2] = racer->position[2] - other->position[2];
        separationLength =
            __builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                            direction[2] * direction[2]);
        contactDistance = (f32)((f64)racer->collisionExtent * RACER_COLLISION_EXTENT_SCALE +
                                (f64)other->collisionExtent * RACER_COLLISION_EXTENT_SCALE);
        if (separationLength < contactDistance) {
            if (!other->finishMovementFlag && !racer->finishMovementFlag && separationLength > 0) {
                direction[0] /= separationLength;
                direction[1] /= separationLength;
                direction[2] /= separationLength;
                collisionWeight = racer->vehicleParameters->collisionWeight /
                                  (racer->vehicleParameters->collisionWeight +
                                   other->vehicleParameters->collisionWeight);
                memcpy(auxiliary, racer->chassisEndpoints[0], sizeof(f32) * 3);
                racer->chassisEndpoints[0][0] =
                    (other->position[0] + direction[0] * contactDistance) +
                    (racer->chassisEndpoints[0][0] - racer->position[0]);
                racer->chassisEndpoints[0][1] =
                    (other->position[1] + direction[1] * contactDistance) +
                    (racer->chassisEndpoints[0][1] - racer->position[1]);
                racer->chassisEndpoints[0][2] =
                    (other->position[2] + direction[2] * contactDistance) +
                    (racer->chassisEndpoints[0][2] - racer->position[2]);
                racer->velocity[0] +=
                    (racer->chassisEndpoints[0][0] - auxiliary[0]) * collisionWeight;
                racer->velocity[1] +=
                    (racer->chassisEndpoints[0][1] - auxiliary[1]) * collisionWeight;
                racer->velocity[2] +=
                    (racer->chassisEndpoints[0][2] - auxiliary[2]) * collisionWeight;
                racer->previousVelocity[0] +=
                    (racer->chassisEndpoints[0][0] - auxiliary[0]) * collisionWeight;
                racer->previousVelocity[1] +=
                    (racer->chassisEndpoints[0][1] - auxiliary[1]) * collisionWeight;
                racer->previousVelocity[2] +=
                    (racer->chassisEndpoints[0][2] - auxiliary[2]) * collisionWeight;
                other->velocity[0] =
                    (f32)((f64)other->velocity[0] -
                          (f64)(racer->chassisEndpoints[0][0] - auxiliary[0]) *
                              (COLLISION_WEIGHT_COMPLEMENT_DOUBLE - (f64)collisionWeight));
                other->velocity[1] =
                    (f32)((f64)other->velocity[1] -
                          (f64)(racer->chassisEndpoints[0][1] - auxiliary[1]) *
                              (COLLISION_WEIGHT_COMPLEMENT_DOUBLE - (f64)collisionWeight));
                other->velocity[2] =
                    (f32)((f64)other->velocity[2] -
                          (f64)(racer->chassisEndpoints[0][2] - auxiliary[2]) *
                              (COLLISION_WEIGHT_COMPLEMENT_DOUBLE - (f64)collisionWeight));
                other->previousVelocity[0] =
                    (f32)((f64)other->previousVelocity[0] -
                          (f64)(racer->chassisEndpoints[0][0] - auxiliary[0]) *
                              (COLLISION_WEIGHT_COMPLEMENT_DOUBLE - (f64)collisionWeight));
                other->previousVelocity[1] =
                    (f32)((f64)other->previousVelocity[1] -
                          (f64)(racer->chassisEndpoints[0][1] - auxiliary[1]) *
                              (COLLISION_WEIGHT_COMPLEMENT_DOUBLE - (f64)collisionWeight));
                other->previousVelocity[2] =
                    (f32)((f64)other->previousVelocity[2] -
                          (f64)(racer->chassisEndpoints[0][2] - auxiliary[2]) *
                              (COLLISION_WEIGHT_COMPLEMENT_DOUBLE - (f64)collisionWeight));
                other->inputEffectFrames =
                    (s32)(collisionWeight * RACER_COLLISION_INPUT_EFFECT_FRAMES);
                racer->inputEffectFrames = (s32)((COLLISION_WEIGHT_COMPLEMENT - collisionWeight) *
                                                 RACER_COLLISION_INPUT_EFFECT_FRAMES);
                response[0] = -direction[0];
                response[1] = -direction[1];
                response[2] = -direction[2];
                ApplyRacerImpactDamage(other, direction, 0);
                ApplyRacerImpactDamage(racer, response, 0);
                if (racer->lastRateLimitedSoundTick <
                    g_nSimulationTick - RACER_COLLISION_SOUND_INTERVAL) {
                    volume = (contactDistance - separationLength) * RACER_COLLISION_SOUND_SCALE;
                    if (!(volume <= COLLISION_SOUND_LIMIT_TEST)) {
                        volume = COLLISION_SOUND_LIMIT_VALUE;
                    }
                    soundVolume = 0;
                    if (!(volume <= 0)) {
                        volume = (contactDistance - separationLength) * RACER_COLLISION_SOUND_SCALE;
                        if (!(volume <= COLLISION_SOUND_CLAMP_TEST)) {
                            volume = COLLISION_SOUND_CLAMP_VALUE;
                        }
                        soundVolume = (s32)volume;
                    }
                    PlayRacerSpatialSoundWithParameters(racer, RACER_COLLISION_SOUND, soundVolume);
                    racer->lastRateLimitedSoundTick = g_nSimulationTick;
                }
            }
            racer->racerContactFlag = 1;
            other->racerContactFlag = 1;
        }
        memcpy(response, other->frameDisplacement, sizeof(f32) * 3);
        if ((response[0] != 0 || response[1] != 0 || response[2] != 0) && separationLength > 0) {
            direction[0] /= separationLength;
            direction[1] /= separationLength;
            direction[2] /= separationLength;
            NormalizeVectorComponentsUnchecked(&response[0], &response[1], &response[2]);
            proximity = DotProduct3(direction, response);
            if (proximity > 0) {
                proximity = 0;
            }
            proximity = (proximity / separationLength) * RACER_PROXIMITY_SCALE;
            proximityFactor -= proximity;
        }
    }
    if (racer->trackProbe.racePosition != 1 && racerIndex >= g_nRaceLocalPlayerCount) {
        other = &g_adRacerPhysicsStates
                    [g_anLapProgressRacerOrder[(racer->trackProbe.lapProgressOrderIndex + 1) %
                                               g_nCollisionRacerLimit]];
        progressGap = (u16)other->trackProbe.path.progress - (u16)racer->trackProbe.path.progress;
        if (progressGap < 0) {
            progressGap += RACER_LAP_PROGRESS_PERIOD;
        }
        if (progressGap > RACER_GAP_RESPONSE_START) {
            proximityFactor =
                (f32)((f64)proximityFactor + (f64)(f32)(progressGap - RACER_GAP_RESPONSE_START) *
                                                 ((f64)g_pRacerNeighborResponse->distanceResponse *
                                                  RACER_GAP_RESPONSE_SCALE));
        }
        if (other->controlMode == 0 && progressGap < RACER_NEIGHBOR_RESPONSE_RANGE) {
            otherSpeed = __builtin_sqrtf(other->velocity[0] * other->velocity[0] +
                                         other->velocity[1] * other->velocity[1] +
                                         other->velocity[2] * other->velocity[2]);
            currentSpeed = __builtin_sqrtf(racer->velocity[0] * racer->velocity[0] +
                                           racer->velocity[1] * racer->velocity[1] +
                                           racer->velocity[2] * racer->velocity[2]);
            if (currentSpeed < otherSpeed + FASTER_NEIGHBOR_SPEED_MARGIN) {
                proximityFactor += g_pRacerNeighborResponse->fasterNeighborResponse;
            }
        }
        other = &g_adRacerPhysicsStates
                    [g_anLapProgressRacerOrder[(racer->trackProbe.lapProgressOrderIndex - 1 +
                                                g_nCollisionRacerLimit) %
                                               g_nCollisionRacerLimit]];
        progressGap = (u16)racer->trackProbe.path.progress - (u16)other->trackProbe.path.progress;
        if (progressGap < 0) {
            progressGap += RACER_LAP_PROGRESS_PERIOD;
        }
        if (other->controlMode == 0 && progressGap < RACER_NEIGHBOR_RESPONSE_RANGE) {
            currentSpeed = __builtin_sqrtf(racer->velocity[0] * racer->velocity[0] +
                                           racer->velocity[1] * racer->velocity[1] +
                                           racer->velocity[2] * racer->velocity[2]);
            otherSpeed = __builtin_sqrtf(other->velocity[0] * other->velocity[0] +
                                         other->velocity[1] * other->velocity[1] +
                                         other->velocity[2] * other->velocity[2]);
            if (otherSpeed - SLOWER_NEIGHBOR_SPEED_MARGIN <
                currentSpeed - SLOWER_NEIGHBOR_SPEED_MARGIN) {
                proximityFactor -= g_pRacerNeighborResponse->slowerNeighborResponse;
            }
        }
    }
    if ((racer->frontTrackContact.kind == -1 || racer->rearTrackContact.kind == -1) &&
        !g_nFinishDetectionDisabled) {
        direction[0] = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
        direction[1] = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
        direction[2] = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
        chassisLength = __builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                                        direction[2] * direction[2]);
        CrossProductWithXAxisFallback(
            racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample],
            racer->trackProbe.path.sampleLateralDirections[racer->trackProbe.path.activeSample],
            auxiliary);
        NormalizeVectorComponentsUnchecked(&auxiliary[0], &auxiliary[1], &auxiliary[2]);
        chassisProjection = DotProduct3(direction, auxiliary);
        alignmentCorrection = 0;
        if ((f64)chassisProjection < (f64)chassisLength * CHASSIS_ALIGNMENT_MINIMUM) {
            alignmentCorrection = (f32)((f64)chassisProjection +
                                        (f64)chassisLength * CHASSIS_ALIGNMENT_LOWER_CORRECTION);
        }
        if ((f64)chassisLength * CHASSIS_ALIGNMENT_MAXIMUM < (f64)chassisProjection) {
            alignmentCorrection =
                (f32)((f64)chassisProjection - (f64)chassisLength * CHASSIS_ALIGNMENT_MAXIMUM);
        }
        racer->chassisEndpoints[0][0] -= auxiliary[0] * alignmentCorrection;
        racer->chassisEndpoints[0][1] -= auxiliary[1] * alignmentCorrection;
        racer->chassisEndpoints[0][2] -= auxiliary[2] * alignmentCorrection;
    }
    if ((racerIndex & 1) == (g_nSimulationTick & 1) || racer->camera || g_nRacerMovementMode == 0) {
        RunActiveTrackMovementProbe(racer->lastFrontProbePosition,
                                    racer->chassisEndpoints[0],
                                    (s32)racer->pModelRoot->movementProbeRadius,
                                    &racer->frontTrackContact);
        memcpy(racer->lastFrontProbePosition, racer->chassisEndpoints[0], sizeof(f32) * 3);
        memcpy(response, racer->frontTrackContact.velocityCorrection, sizeof(f32) * 3);
        correctionLength = __builtin_sqrtf(response[0] * response[0] + response[1] * response[1] +
                                           response[2] * response[2]);
        if (correctionLength > 0) {
            response[0] /= correctionLength;
            response[1] /= correctionLength;
            response[2] /= correctionLength;
            correctionProjection = -DotProduct3(racer->velocity, response);
            if (correctionProjection < correctionLength) {
                correctionLength = correctionProjection;
            }
            racer->frontTrackContact.velocityCorrection[0] = response[0] * correctionLength;
            racer->frontTrackContact.velocityCorrection[1] = response[1] * correctionLength;
            racer->frontTrackContact.velocityCorrection[2] = response[2] * correctionLength;
        }
        racer->velocity[0] += racer->frontTrackContact.velocityCorrection[0];
        racer->velocity[1] += racer->frontTrackContact.velocityCorrection[1];
        racer->velocity[2] += racer->frontTrackContact.velocityCorrection[2];
    }
    memcpy(rearPreviousPosition, racer->chassisEndpoints[1], sizeof(f32) * 3);
    racer->chassisEndpoints[1][0] += racer->previousVelocity[0];
    racer->chassisEndpoints[1][1] += racer->previousVelocity[1];
    racer->chassisEndpoints[1][2] += racer->previousVelocity[2];
    direction[0] = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
    direction[1] = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
    direction[2] = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
    NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
    memcpy(response, racer->chassisEndpoints[1], sizeof(f32) * 3);
    racer->chassisEndpoints[1][0] =
        racer->chassisEndpoints[0][0] - direction[0] * racer->collisionExtent;
    racer->chassisEndpoints[1][1] =
        racer->chassisEndpoints[0][1] - direction[1] * racer->collisionExtent;
    racer->chassisEndpoints[1][2] =
        racer->chassisEndpoints[0][2] - direction[2] * racer->collisionExtent;
    if (racer->rearTrackContact.surfaceCorrection[0] != 0 ||
        racer->rearTrackContact.surfaceCorrection[1] != 0 ||
        racer->rearTrackContact.surfaceCorrection[2] != 0 ||
        racer->frontTrackContact.surfaceCorrection[0] != 0 ||
        racer->frontTrackContact.surfaceCorrection[1] != 0 ||
        racer->frontTrackContact.surfaceCorrection[2] != 0) {
        if (input->buttons & mapping->secondaryActionMask) {
            if (!g_nFinishDetectionDisabled ||
                g_nLoadedRaceTrackIndex == RACER_ALTERNATE_MOVEMENT_SCENE) {
                racer->previousVelocity[0] =
                    (f32)((f64)racer->previousVelocity[0] +
                          ((f64)(racer->chassisEndpoints[1][0] - rearPreviousPosition[0]) *
                               REAR_MOVEMENT_HELD_RESPONSE -
                           (f64)racer->previousVelocity[0]));
                racer->previousVelocity[1] =
                    (f32)((f64)racer->previousVelocity[1] +
                          ((f64)(racer->chassisEndpoints[1][1] - rearPreviousPosition[1]) *
                               REAR_MOVEMENT_HELD_RESPONSE -
                           (f64)racer->previousVelocity[1]));
                racer->previousVelocity[2] =
                    (f32)((f64)racer->previousVelocity[2] +
                          ((f64)(racer->chassisEndpoints[1][2] - rearPreviousPosition[2]) *
                               REAR_MOVEMENT_HELD_RESPONSE -
                           (f64)racer->previousVelocity[2]));
            } else {
                racer->previousVelocity[0] =
                    (f32)((f64)racer->previousVelocity[0] +
                          ((f64)(racer->chassisEndpoints[1][0] - rearPreviousPosition[0]) *
                               REAR_MOVEMENT_ALTERNATE_RESPONSE -
                           (f64)racer->previousVelocity[0]));
                racer->previousVelocity[1] =
                    (f32)((f64)racer->previousVelocity[1] +
                          ((f64)(racer->chassisEndpoints[1][1] - rearPreviousPosition[1]) *
                               REAR_MOVEMENT_ALTERNATE_RESPONSE -
                           (f64)racer->previousVelocity[1]));
                racer->previousVelocity[2] =
                    (f32)((f64)racer->previousVelocity[2] +
                          ((f64)(racer->chassisEndpoints[1][2] - rearPreviousPosition[2]) *
                               REAR_MOVEMENT_ALTERNATE_RESPONSE -
                           (f64)racer->previousVelocity[2]));
            }
        } else {
            racer->previousVelocity[0] =
                (f32)((f64)racer->previousVelocity[0] +
                      ((f64)(racer->chassisEndpoints[1][0] - rearPreviousPosition[0]) *
                           REAR_MOVEMENT_DEFAULT_RESPONSE -
                       (f64)racer->previousVelocity[0]));
            racer->previousVelocity[1] =
                (f32)((f64)racer->previousVelocity[1] +
                      ((f64)(racer->chassisEndpoints[1][1] - rearPreviousPosition[1]) *
                           REAR_MOVEMENT_DEFAULT_RESPONSE -
                       (f64)racer->previousVelocity[1]));
            racer->previousVelocity[2] =
                (f32)((f64)racer->previousVelocity[2] +
                      ((f64)(racer->chassisEndpoints[1][2] - rearPreviousPosition[2]) *
                           REAR_MOVEMENT_DEFAULT_RESPONSE -
                       (f64)racer->previousVelocity[2]));
        }
    } else {
        racer->previousVelocity[0] += racer->chassisEndpoints[1][0] - response[0];
        racer->previousVelocity[1] += racer->chassisEndpoints[1][1] - response[1];
        racer->previousVelocity[2] += racer->chassisEndpoints[1][2] - response[2];
    }
    if ((racerIndex & 1) == (g_nSimulationTick & 1) || racer->camera || g_nRacerMovementMode == 0) {
        auxiliary[0] = racer->chassisEndpoints[1][0] - rearPreviousPosition[0];
        auxiliary[1] = racer->chassisEndpoints[1][1] - rearPreviousPosition[1];
        auxiliary[2] = racer->chassisEndpoints[1][2] - rearPreviousPosition[2];
        memcpy(response, racer->chassisEndpoints[1], sizeof(f32) * 3);
        RunActiveTrackMovementProbe(racer->lastRearProbePosition,
                                    racer->chassisEndpoints[1],
                                    (s32)racer->pModelRoot->movementProbeRadius,
                                    &racer->rearTrackContact);
        response[0] = response[0] - racer->chassisEndpoints[1][0];
        response[1] = response[1] - racer->chassisEndpoints[1][1];
        response[2] = response[2] - racer->chassisEndpoints[1][2];
        correctionLength = __builtin_sqrtf(response[0] * response[0] + response[1] * response[1] +
                                           response[2] * response[2]);
        if (racer->collisionExtent * REAR_PROBE_CORRECTION_LIMIT_SCALE < correctionLength) {
            racer->chassisEndpoints[1][0] =
                racer->chassisEndpoints[0][0] -
                racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample][0] *
                    racer->collisionExtent;
            racer->chassisEndpoints[1][1] =
                racer->chassisEndpoints[0][1] -
                racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample][1] *
                    racer->collisionExtent;
            racer->chassisEndpoints[1][2] =
                racer->chassisEndpoints[0][2] -
                racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample][2] *
                    racer->collisionExtent;
        }
        memcpy(racer->lastRearProbePosition, racer->chassisEndpoints[1], sizeof(f32) * 3);
        memcpy(response, racer->rearTrackContact.velocityCorrection, sizeof(f32) * 3);
        correctionLength = __builtin_sqrtf(response[0] * response[0] + response[1] * response[1] +
                                           response[2] * response[2]);
        if (correctionLength > 0) {
            response[0] /= correctionLength;
            response[1] /= correctionLength;
            response[2] /= correctionLength;
            correctionProjection = -DotProduct3(auxiliary, response);
            if (correctionProjection < correctionLength) {
                correctionLength = correctionProjection;
            }
            racer->rearTrackContact.velocityCorrection[0] = response[0] * correctionLength;
            racer->rearTrackContact.velocityCorrection[1] = response[1] * correctionLength;
            racer->rearTrackContact.velocityCorrection[2] = response[2] * correctionLength;
        }
        racer->previousVelocity[0] += racer->rearTrackContact.velocityCorrection[0];
        racer->previousVelocity[1] += racer->rearTrackContact.velocityCorrection[1];
        racer->previousVelocity[2] += racer->rearTrackContact.velocityCorrection[2];
    }
    if ((racerIndex & 3) == (g_nSimulationTick & 3)) {
        memcpy(response, racer->chassisEndpoints[0], sizeof(f32) * 3);
        memcpy(auxiliary, racer->chassisEndpoints[1], sizeof(f32) * 3);
        QueryCurrentTrackTwoSidedCrossings(response, auxiliary, direction);
        racer->velocity[0] += direction[0] * TRACK_CROSSING_VELOCITY_SCALE;
        racer->velocity[1] += direction[1] * TRACK_CROSSING_VELOCITY_SCALE;
        racer->velocity[2] += direction[2] * TRACK_CROSSING_VELOCITY_SCALE;
        racer->previousVelocity[0] += direction[0] * TRACK_CROSSING_VELOCITY_SCALE;
        racer->previousVelocity[1] += direction[1] * TRACK_CROSSING_VELOCITY_SCALE;
        racer->previousVelocity[2] += direction[2] * TRACK_CROSSING_VELOCITY_SCALE;
    }
    directionResponse = (velocityLength + racer->vehicleParameters->directionResponseSpeedOffset) /
                        racer->vehicleParameters->directionResponseSpeedDivisor;
    if ((f64)directionResponse > DIRECTION_RESPONSE_MAXIMUM_TEST) {
        directionResponse = DIRECTION_RESPONSE_MAXIMUM;
    }
    if ((f64)directionResponse < DIRECTION_RESPONSE_MINIMUM_TEST) {
        directionResponse = DIRECTION_RESPONSE_MINIMUM;
    }
    direction[0] = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
    direction[1] = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
    direction[2] = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
    NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
    racer->forwardDirection[0] += (direction[0] - racer->forwardDirection[0]) * directionResponse;
    racer->forwardDirection[1] += (direction[1] - racer->forwardDirection[1]) * directionResponse;
    racer->forwardDirection[2] += (direction[2] - racer->forwardDirection[2]) * directionResponse;
    NormalizeVectorComponentsUnchecked(
        &racer->forwardDirection[0], &racer->forwardDirection[1], &racer->forwardDirection[2]);
    if ((pressedButtons & mapping->boostButtonMask) && racer->availableBoostCharges &&
        (f64)racer->boostStrength < BOOST_ACTIVATION_STRENGTH_LIMIT) {
        racer->boostStrength =
            (f32)((f64)racer->boostStrength + BOOST_ACTIVATION_STRENGTH_INCREASE);
        if (!(g_dwRacerInputOptions & RACER_OPTION_UNLIMITED_BOOST)) {
            --racer->availableBoostCharges;
            racer->boostTimers[racer->availableBoostCharges] = RACER_BOOST_CHARGE_TIMER;
        }
        racer->raceEventFlags |= RACER_EVENT_BOOST_ACTIVATED;
    }
    if ((racerIndex & 1) == (g_nSimulationTick & 1) || racer->camera || g_nRacerMovementMode == 0) {
        if (racer->rearTrackContact.velocityCorrection[0] == 0 &&
            racer->rearTrackContact.velocityCorrection[1] == 0 &&
            racer->rearTrackContact.velocityCorrection[2] == 0) {
            if (racer->rearContactFrames) {
                contactKindMask = racer->rearTrackContact.contactKindMask;
                racer->rearTrackContact = racer->cachedRearTrackContact;
                racer->rearTrackContact.contactKindMask = contactKindMask;
                --racer->rearContactFrames;
            } else {
                racer->cachedRearTrackContact = racer->rearTrackContact;
            }
        } else {
            racer->cachedRearTrackContact = racer->rearTrackContact;
            racer->rearContactFrames = RACER_CONTACT_PERSISTENCE_FRAMES;
        }
        if (racer->frontTrackContact.velocityCorrection[0] == 0 &&
            racer->frontTrackContact.velocityCorrection[1] == 0 &&
            racer->frontTrackContact.velocityCorrection[2] == 0) {
            if (racer->frontContactFrames) {
                contactKindMask = racer->frontTrackContact.contactKindMask;
                racer->frontTrackContact = racer->cachedFrontTrackContact;
                racer->frontTrackContact.contactKindMask = contactKindMask;
                --racer->frontContactFrames;
            } else {
                racer->cachedFrontTrackContact = racer->frontTrackContact;
            }
        } else {
            racer->cachedFrontTrackContact = racer->frontTrackContact;
            racer->frontContactFrames = RACER_CONTACT_PERSISTENCE_FRAMES;
        }
    }
    if (racer->boostStrength > 0) {
        racer->boostStrength = (f32)((f64)racer->boostStrength - BOOST_DECAY_PER_FRAME);
        movementEffectMode = RACER_MOVEMENT_EFFECT_BOOST;
        if (racer->soundRacerIndex < g_nRaceLocalPlayerCount && g_nSimulationTick % 3 == 0) {
            RequestRacerControllerRumble(racer, 1, 2);
        }
    } else {
        racer->boostStrength = 0;
    }
    for (i = 0; i < racer->boostTimerCount; ++i) {
        if (racer->boostTimers[i] != -1) {
            --racer->boostTimers[i];
            if (racer->boostTimers[i] == 0) {
                --racer->boostTimerCount;
            }
        }
    }
    if ((racer->frontTrackContact.velocityCorrection[0] != 0 ||
         racer->frontTrackContact.velocityCorrection[1] != 0 ||
         racer->frontTrackContact.velocityCorrection[2] != 0) &&
        racer->soundRacerIndex < g_nActiveRaceViewportCount) {
        impactLength = __builtin_sqrtf(racer->frontTrackContact.velocityCorrection[0] *
                                           racer->frontTrackContact.velocityCorrection[0] +
                                       racer->frontTrackContact.velocityCorrection[1] *
                                           racer->frontTrackContact.velocityCorrection[1] +
                                       racer->frontTrackContact.velocityCorrection[2] *
                                           racer->frontTrackContact.velocityCorrection[2]);
        if (impactLength > CONTACT_RUMBLE_THRESHOLD ||
            (racer->frontTrackContact.kind == 0 &&
             impactLength > DEFAULT_CONTACT_RUMBLE_THRESHOLD)) {
            rumbleStrength = impactLength * CONTACT_RUMBLE_SCALE;
            if (!(rumbleStrength <= CONTACT_RUMBLE_MAXIMUM)) {
                rumbleStrength = CONTACT_RUMBLE_MAXIMUM;
            }
            rumbleRequest = 1;
            if (!(rumbleStrength <= CONTACT_RUMBLE_MINIMUM)) {
                rumbleStrength = impactLength * CONTACT_RUMBLE_SCALE;
                if (!(rumbleStrength <= CONTACT_RUMBLE_MAXIMUM)) {
                    rumbleStrength = CONTACT_RUMBLE_MAXIMUM;
                }
                rumbleRequest = (s32)rumbleStrength;
            }
            RequestRacerControllerRumble(racer, rumbleRequest, 0);
        }
        if (racer->lastRateLimitedSoundTick < g_nSimulationTick - 5) {
            if (impactLength > CONTACT_SOUND_IMPACT_MAXIMUM) {
                impactLength = CONTACT_SOUND_IMPACT_MAXIMUM;
            }
            if (impactLength > ALTERNATE_CONTACT_SOUND_THRESHOLD &&
                racer->frontTrackContact.kind == 3) {
                contactSoundVolume = (f64)(impactLength - ALTERNATE_CONTACT_SOUND_THRESHOLD) *
                                     ALTERNATE_CONTACT_SOUND_SCALE;
                if (!(contactSoundVolume <= ALTERNATE_CONTACT_SOUND_MAXIMUM)) {
                    contactSoundVolume = ALTERNATE_CONTACT_SOUND_MAXIMUM;
                }
                soundVolume = 0;
                if (!(contactSoundVolume <= 0)) {
                    contactSoundVolume = (f64)(impactLength - ALTERNATE_CONTACT_SOUND_THRESHOLD) *
                                         ALTERNATE_CONTACT_SOUND_SCALE;
                    if (!(contactSoundVolume <= ALTERNATE_CONTACT_SOUND_MAXIMUM)) {
                        contactSoundVolume = ALTERNATE_CONTACT_SOUND_MAXIMUM;
                    }
                    soundVolume = (s32)contactSoundVolume;
                }
                PlayRacerSpatialSoundWithParameters(racer, 8, soundVolume);
                racer->lastRateLimitedSoundTick = g_nSimulationTick;
            } else if (impactLength > DEFAULT_CONTACT_SOUND_THRESHOLD &&
                       racer->frontTrackContact.kind == 0) {
                contactSoundVolume = (f64)(impactLength - DEFAULT_CONTACT_SOUND_THRESHOLD) *
                                     DEFAULT_CONTACT_SOUND_SCALE;
                if (!(contactSoundVolume <= DEFAULT_CONTACT_SOUND_MAXIMUM)) {
                    contactSoundVolume = DEFAULT_CONTACT_SOUND_MAXIMUM;
                }
                soundVolume = 0;
                if (!(contactSoundVolume <= 0)) {
                    contactSoundVolume = (f64)(impactLength - DEFAULT_CONTACT_SOUND_THRESHOLD) *
                                         DEFAULT_CONTACT_SOUND_SCALE;
                    if (!(contactSoundVolume <= DEFAULT_CONTACT_SOUND_MAXIMUM)) {
                        contactSoundVolume = DEFAULT_CONTACT_SOUND_MAXIMUM;
                    }
                    soundVolume = (s32)contactSoundVolume;
                }
                PlayRacerSpatialSoundWithParameters(racer, 9, soundVolume);
                racer->lastRateLimitedSoundTick = g_nSimulationTick;
            }
        }
    }
    if (racer->frontTrackContact.surfaceCorrection[0] != 0 ||
        racer->frontTrackContact.surfaceCorrection[1] != 0 ||
        racer->frontTrackContact.surfaceCorrection[2] != 0) {
        CrossProductWithXAxisFallback(
            racer->forwardDirection, racer->frontTrackContact.surfaceCorrection, surfaceLateral);
        CrossProductWithXAxisFallback(
            racer->frontTrackContact.surfaceCorrection, surfaceLateral, response);
        NormalizeVectorComponentsUnchecked(
            &surfaceLateral[0], &surfaceLateral[1], &surfaceLateral[2]);
        NormalizeVectorComponentsUnchecked(&response[0], &response[1], &response[2]);
        CrossProductWithXAxisFallback(surfaceLateral, racer->forwardDirection, surfaceUp);
        NormalizeVectorComponentsUnchecked(&surfaceUp[0], &surfaceUp[1], &surfaceUp[2]);
        steeringScale = (STEERING_SPEED_REFERENCE - velocityLength) * STEERING_LOW_SPEED_SCALE;
        if (steeringScale < 0) {
            steeringScale = 0;
        }
        steeringScale += STEERING_BASE_SCALE;
        NormalizeVectorComponentsUnchecked(
            &racer->forwardDirection[0], &racer->forwardDirection[1], &racer->forwardDirection[2]);
        steeringAngle = (f32)((f64)(steeringScale * steering) * STEERING_ANGLE_SCALE);
        steeringCosine = cosf(steeringAngle);
        steeringSine = sinf(steeringAngle);
        racer->forwardDirection[0] =
            steeringCosine * racer->forwardDirection[0] + steeringSine * surfaceLateral[0];
        racer->forwardDirection[1] =
            steeringCosine * racer->forwardDirection[1] + steeringSine * surfaceLateral[1];
        racer->forwardDirection[2] =
            steeringCosine * racer->forwardDirection[2] + steeringSine * surfaceLateral[2];
        NormalizeVectorComponentsUnchecked(
            &racer->forwardDirection[0], &racer->forwardDirection[1], &racer->forwardDirection[2]);
        if (!g_nFinishDetectionDisabled) {
            headingProjection = DotProduct3(racer->forwardDirection, surfaceUp);
            response[0] = racer->forwardDirection[0] - surfaceUp[0] * headingProjection;
            response[1] = racer->forwardDirection[1] - surfaceUp[1] * headingProjection;
            response[2] = racer->forwardDirection[2] - surfaceUp[2] * headingProjection;
            headingDeficit =
                (f32)((f64)DotProduct3(response,
                                       racer->trackProbe.path
                                           .sampleDirections[racer->trackProbe.path.activeSample]) -
                      TRACK_DIRECTION_PROJECTION_MINIMUM);
            if (headingDeficit < 0) {
                racer->forwardDirection[0] -=
                    racer->trackProbe.path
                        .sampleDirections[racer->trackProbe.path.activeSample][0] *
                    headingDeficit;
                racer->forwardDirection[1] -=
                    racer->trackProbe.path
                        .sampleDirections[racer->trackProbe.path.activeSample][1] *
                    headingDeficit;
                racer->forwardDirection[2] -=
                    racer->trackProbe.path
                        .sampleDirections[racer->trackProbe.path.activeSample][2] *
                    headingDeficit;
                NormalizeVectorComponentsUnchecked(&racer->forwardDirection[0],
                                                   &racer->forwardDirection[1],
                                                   &racer->forwardDirection[2]);
                if (racer->frontTrackContact.kind >= 0) {
                    response[0] = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
                    response[1] = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
                    response[2] = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
                    NormalizeVectorComponentsUnchecked(&response[0], &response[1], &response[2]);
                    racer->velocity[0] +=
                        racer->trackProbe.path
                            .sampleDirections[racer->trackProbe.path.activeSample][0] *
                        TRACK_DIRECTION_NUDGE;
                    racer->velocity[1] +=
                        racer->trackProbe.path
                            .sampleDirections[racer->trackProbe.path.activeSample][1] *
                        TRACK_DIRECTION_NUDGE;
                    racer->velocity[2] +=
                        racer->trackProbe.path
                            .sampleDirections[racer->trackProbe.path.activeSample][2] *
                        TRACK_DIRECTION_NUDGE;
                    sideNudge = NEGATIVE_TRACK_SIDE_NUDGE;
                    if (racer->trackProbe.path
                            .sampleSideOffsets[racer->trackProbe.path.activeSample] >= 0) {
                        sideNudge = POSITIVE_TRACK_SIDE_NUDGE;
                    }
                    racer->velocity[0] +=
                        racer->trackProbe.path
                            .sampleLateralDirections[racer->trackProbe.path.activeSample][0] *
                        sideNudge;
                    racer->velocity[1] +=
                        racer->trackProbe.path
                            .sampleLateralDirections[racer->trackProbe.path.activeSample][1] *
                        sideNudge;
                    racer->velocity[2] +=
                        racer->trackProbe.path
                            .sampleLateralDirections[racer->trackProbe.path.activeSample][2] *
                        sideNudge;
                }
            }
        }
        longitudinalDrag = g_afContactLongitudinalDrag[racer->frontTrackContact.kind] *
                           racer->vehicleParameters->longitudinalDrag;
        if (input->buttons & mapping->forcedMovementButtonMask) {
            if (g_nRacerMovementMode != 0 && g_nFinishDetectionDisabled != 0 &&
                velocityLength < LOW_SPEED_BRAKE_THRESHOLD && racer->rearTrackContact.kind == 0) {
                racer->velocity[0] =
                    (f32)((f64)racer->velocity[0] -
                          (f64)racer->forwardDirection[0] * LOW_SPEED_BRAKE_IMPULSE);
                racer->velocity[1] =
                    (f32)((f64)racer->velocity[1] -
                          (f64)racer->forwardDirection[1] * LOW_SPEED_BRAKE_IMPULSE);
                racer->velocity[2] =
                    (f32)((f64)racer->velocity[2] -
                          (f64)racer->forwardDirection[2] * LOW_SPEED_BRAKE_IMPULSE);
            } else if (velocityLength > BRAKE_SPEED_REFERENCE) {
                longitudinalDrag *= HIGH_SPEED_BRAKE_DRAG_SCALE;
            } else {
                longitudinalDrag *=
                    (BRAKE_SPEED_REFERENCE - velocityLength) + LOW_SPEED_BRAKE_DRAG_BASE;
            }
        }
        lateralSpeed = DotProduct3(surfaceLateral, racer->velocity);
        if (!movementEffectMode) {
            if (input->buttons & mapping->secondaryActionMask) {
                if (lateralSpeed > HELD_SLIDE_POSITIVE_THRESHOLD ||
                    lateralSpeed < HELD_SLIDE_NEGATIVE_THRESHOLD) {
                    movementEffectMode = RACER_MOVEMENT_EFFECT_HELD_SLIDE;
                }
            } else if ((f64)lateralSpeed > SLIDE_POSITIVE_THRESHOLD ||
                       (f64)lateralSpeed < SLIDE_NEGATIVE_THRESHOLD) {
                movementEffectMode = RACER_MOVEMENT_EFFECT_SLIDE;
            }
        }
        if (racer->frontTrackContact.kind >= 0) {
            lateralSpeed *= g_afContactTraction[racer->frontTrackContact.kind];
        }
        if ((!g_nFinishDetectionDisabled ||
             g_nLoadedRaceTrackIndex == RACER_ALTERNATE_MOVEMENT_SCENE) &&
            (input->buttons & mapping->secondaryActionMask)) {
            lateralSpeed = (f32)((f64)lateralSpeed * HELD_LATERAL_FRICTION_SCALE);
        }
        if (racer->inputEffectFrames) {
            lateralSpeed = 0;
        }
        lateralSpeed *= racer->vehicleParameters->lateralFriction;
        racer->velocity[0] -= surfaceLateral[0] * lateralSpeed;
        racer->velocity[1] -= surfaceLateral[1] * lateralSpeed;
        racer->velocity[2] -= surfaceLateral[2] * lateralSpeed;
        longitudinalSpeed = DotProduct3(racer->forwardDirection, racer->velocity);
        if (racer->frontTrackContact.kind >= 0) {
            longitudinalSpeed *= g_afContactTraction[racer->frontTrackContact.kind];
        }
        racer->velocity[0] -= (racer->forwardDirection[0] * longitudinalSpeed) * longitudinalDrag;
        racer->velocity[1] -= (racer->forwardDirection[1] * longitudinalSpeed) * longitudinalDrag;
        racer->velocity[2] -= (racer->forwardDirection[2] * longitudinalSpeed) * longitudinalDrag;
        if (input->buttons & mapping->speedControlMask) {
            proximityFactor *= g_flAccelerationRaceScale;
            if ((!g_nFinishDetectionDisabled ||
                 g_nLoadedRaceTrackIndex == RACER_ALTERNATE_MOVEMENT_SCENE) &&
                (g_dwRacerInputOptions & RACER_OPTION_INCREASED_ACCELERATION)) {
                proximityFactor = (f32)((f64)proximityFactor * ACCELERATION_OPTION_SCALE);
            }
            if (racer->forwardSpeed - velocityLength < ACCELERATION_SPEED_GAP_THRESHOLD) {
                racer->velocity[0] =
                    (f32)((f64)racer->velocity[0] +
                          (f64)(proximityFactor * racer->forwardDirection[0]) *
                              ((f64)(racer->vehicleParameters->acceleration *
                                     (racer->boostStrength + NEAR_TARGET_BOOST_UNIT)) *
                               NEAR_TARGET_ACCELERATION_SCALE));
                racer->velocity[1] =
                    (f32)((f64)racer->velocity[1] +
                          (f64)(proximityFactor * racer->forwardDirection[1]) *
                              ((f64)(racer->vehicleParameters->acceleration *
                                     (racer->boostStrength + NEAR_TARGET_BOOST_UNIT)) *
                               NEAR_TARGET_ACCELERATION_SCALE));
                racer->velocity[2] =
                    (f32)((f64)racer->velocity[2] +
                          (f64)(proximityFactor * racer->forwardDirection[2]) *
                              ((f64)(racer->vehicleParameters->acceleration *
                                     (racer->boostStrength + NEAR_TARGET_BOOST_UNIT)) *
                               NEAR_TARGET_ACCELERATION_SCALE));
            } else {
                racer->velocity[0] = (f32)((f64)racer->velocity[0] +
                                           ((f64)(proximityFactor * racer->forwardDirection[0]) *
                                            ((f64)(racer->vehicleParameters->acceleration *
                                                   (racer->boostStrength + FAR_TARGET_BOOST_UNIT)) *
                                             FAR_TARGET_ACCELERATION_SCALE)) *
                                               FAR_TARGET_ACCELERATION_REDUCTION);
                racer->velocity[1] = (f32)((f64)racer->velocity[1] +
                                           ((f64)(proximityFactor * racer->forwardDirection[1]) *
                                            ((f64)(racer->vehicleParameters->acceleration *
                                                   (racer->boostStrength + FAR_TARGET_BOOST_UNIT)) *
                                             FAR_TARGET_ACCELERATION_SCALE)) *
                                               FAR_TARGET_ACCELERATION_REDUCTION);
                racer->velocity[2] = (f32)((f64)racer->velocity[2] +
                                           ((f64)(proximityFactor * racer->forwardDirection[2]) *
                                            ((f64)(racer->vehicleParameters->acceleration *
                                                   (racer->boostStrength + FAR_TARGET_BOOST_UNIT)) *
                                             FAR_TARGET_ACCELERATION_SCALE)) *
                                               FAR_TARGET_ACCELERATION_REDUCTION);
            }
        }
        steeringScale = steering;
        if (input->buttons & mapping->secondaryActionMask) {
            steeringScale += steeringScale;
        }
        bankingTarget[0] = surfaceUp[0] + surfaceLateral[0] * steeringScale;
        bankingTarget[1] = surfaceUp[1] + surfaceLateral[1] * steeringScale;
        bankingTarget[2] = surfaceUp[2] + surfaceLateral[2] * steeringScale;
        NormalizeVectorComponentsUnchecked(&bankingTarget[0], &bankingTarget[1], &bankingTarget[2]);
        bankingTarget[0] -= currentUp[0];
        bankingTarget[1] -= currentUp[1];
        bankingTarget[2] -= currentUp[2];
        racer->upVectorOffset[0] =
            (f32)((f64)racer->upVectorOffset[0] +
                  (f64)(bankingTarget[0] - racer->upVectorOffset[0]) * BANK_RESPONSE);
        racer->upVectorOffset[1] =
            (f32)((f64)racer->upVectorOffset[1] +
                  (f64)(bankingTarget[1] - racer->upVectorOffset[1]) * BANK_RESPONSE);
        racer->upVectorOffset[2] =
            (f32)((f64)racer->upVectorOffset[2] +
                  (f64)(bankingTarget[2] - racer->upVectorOffset[2]) * BANK_RESPONSE);
        NormalizeVectorComponentsUnchecked(
            &racer->upVector[0], &racer->upVector[1], &racer->upVector[2]);
        if (racer->frontTrackContact.kind == 3) {
            response[0] = racer->gravity.acceleration[0];
            response[1] = racer->gravity.acceleration[1];
            response[2] = racer->gravity.acceleration[2];
            NormalizeVectorComponentsUnchecked(&response[0], &response[1], &response[2]);
            longitudinalSpeed = DotProduct3(response, racer->velocity);
            if (longitudinalSpeed > 0) {
                longitudinalSpeed = 0;
            }
            racer->velocity[0] -= response[0] * longitudinalSpeed;
            racer->velocity[1] -= response[1] * longitudinalSpeed;
            racer->velocity[2] -= response[2] * longitudinalSpeed;
            if (racer->soundRacerIndex < g_nRaceLocalPlayerCount) {
                RequestRacerControllerRumble(racer, 2, 2);
            }
        } else if (racer->frontTrackContact.kind == 1 &&
                   racer->soundRacerIndex < g_nRaceLocalPlayerCount) {
            RequestRacerControllerRumble(racer, 2, 4);
        }
    } else {
        racer->frontTrackContact.kind = -1;
        movementEffectMode = RACER_MOVEMENT_EFFECT_NONE;
    }
    racer->upVector[0] = currentUp[0] + racer->upVectorOffset[0];
    racer->upVector[1] = currentUp[1] + racer->upVectorOffset[1];
    racer->upVector[2] = currentUp[2] + racer->upVectorOffset[2];
    NormalizeVectorComponentsUnchecked(
        &racer->upVector[0], &racer->upVector[1], &racer->upVector[2]);
    if (racer->rearTrackContact.surfaceCorrection[0] != 0 ||
        racer->rearTrackContact.surfaceCorrection[1] != 0 ||
        racer->rearTrackContact.surfaceCorrection[2] != 0) {
        CrossProductWithXAxisFallback(
            direction, racer->rearTrackContact.surfaceCorrection, surfaceLateral);
        if (surfaceLateral[0] == 0 && surfaceLateral[1] == 0 && surfaceLateral[2] == 0) {
            direction[0] = (f32)((f64)direction[0] + REAR_CONTACT_PARALLEL_PERTURBATION);
            CrossProductWithXAxisFallback(
                direction, racer->rearTrackContact.surfaceCorrection, surfaceLateral);
        }
        CrossProductWithXAxisFallback(
            racer->rearTrackContact.surfaceCorrection, surfaceLateral, direction);
        NormalizeVectorComponentsUnchecked(
            &surfaceLateral[0], &surfaceLateral[1], &surfaceLateral[2]);
        lateralSpeed = DotProduct3(surfaceLateral, racer->previousVelocity);
        if (input->buttons & mapping->secondaryActionMask) {
            lateralSpeed = 0;
        }
        if (racer->rearTrackContact.kind >= 0) {
            lateralSpeed *= g_afContactTraction[racer->rearTrackContact.kind];
        }
        if (racer->inputEffectFrames) {
            lateralSpeed = 0;
        }
        lateralSpeed *= racer->vehicleParameters->lateralFriction;
        racer->previousVelocity[0] -= surfaceLateral[0] * lateralSpeed;
        racer->previousVelocity[1] -= surfaceLateral[1] * lateralSpeed;
        racer->previousVelocity[2] -= surfaceLateral[2] * lateralSpeed;
        if (racer->rearTrackContact.kind == 3) {
            response[0] = racer->gravity.acceleration[0];
            response[1] = racer->gravity.acceleration[1];
            response[2] = racer->gravity.acceleration[2];
            NormalizeVectorComponentsUnchecked(&response[0], &response[1], &response[2]);
            longitudinalSpeed = DotProduct3(response, racer->previousVelocity);
            if (longitudinalSpeed > 0) {
                longitudinalSpeed = 0;
            }
            racer->previousVelocity[0] -= response[0] * longitudinalSpeed;
            racer->previousVelocity[1] -= response[1] * longitudinalSpeed;
            racer->previousVelocity[2] -= response[2] * longitudinalSpeed;
        }
    } else {
        racer->rearTrackContact.kind = -1;
    }
    if (racer->rearContactFrames != RACER_CONTACT_PERSISTENCE_FRAMES) {
        if (input->buttons & mapping->speedControlMask) {
            speedChange = AIRBORNE_SPEED_TARGET - racer->forwardSpeed;
            if (speedChange < 0) {
                speedChange = 0;
            }
            racer->forwardSpeed =
                (f32)((f64)racer->forwardSpeed + (f64)speedChange * AIRBORNE_SPEED_RISE_FACTOR);
        } else {
            racer->forwardSpeed = (f32)((f64)racer->forwardSpeed * AIRBORNE_SPEED_DECAY);
        }
        racer->travelPhaseStep = racer->forwardSpeed;
    } else {
        if (g_nRacerMovementMode != 0) {
            speedChange = racer->forwardSpeed - velocityLength;
            if (speedChange < GROUND_SPEED_SNAP_POSITIVE &&
                speedChange > GROUND_SPEED_SNAP_NEGATIVE) {
                racer->forwardSpeed = velocityLength;
            } else {
                speedResponse = GROUND_SPEED_FAST_RESPONSE;
                if (speedChange > GROUND_SPEED_SLOW_RESPONSE_THRESHOLD) {
                    speedResponse = GROUND_SPEED_SLOW_RESPONSE;
                }
                racer->forwardSpeed =
                    (f32)((f64)racer->forwardSpeed +
                          (f64)(velocityLength - racer->forwardSpeed) * speedResponse);
            }
        }
        racer->travelPhaseStep = DotProduct3(racer->forwardDirection, racer->frameDisplacement);
    }
    racer->travelPhase += racer->travelPhaseStep;
    if (racer->travelPhase > TRAVEL_PHASE_PERIOD) {
        racer->travelPhase -= TRAVEL_PHASE_PERIOD;
    }
    pitch = input->stickY;
    if (pitch < PITCH_INPUT_MINIMUM) {
        pitch = PITCH_INPUT_MINIMUM;
    }
    if (pitch > PITCH_INPUT_MAXIMUM) {
        pitch = PITCH_INPUT_MAXIMUM;
    }
    pitch *= PITCH_INPUT_SCALE;
    racer->position[0] = racer->chassisEndpoints[1][0] +
                         (racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0]) *
                             CHASSIS_POSITION_INTERPOLATION;
    racer->position[1] = racer->chassisEndpoints[1][1] +
                         (racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1]) *
                             CHASSIS_POSITION_INTERPOLATION;
    racer->position[2] = racer->chassisEndpoints[1][2] +
                         (racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2]) *
                             CHASSIS_POSITION_INTERPOLATION;
    frontGravityScale = (f64)pitch * FRONT_PITCH_GRAVITY_SCALE + GRAVITY_UNIT;
    rearGravityScale = (f64)pitch * REAR_PITCH_GRAVITY_SCALE + GRAVITY_UNIT;
    racer->velocity[0] =
        (f32)((f64)racer->velocity[0] + (f64)racer->gravity.acceleration[0] * frontGravityScale);
    racer->velocity[1] =
        (f32)((f64)racer->velocity[1] + (f64)racer->gravity.acceleration[1] * frontGravityScale);
    racer->velocity[2] =
        (f32)((f64)racer->velocity[2] + (f64)racer->gravity.acceleration[2] * frontGravityScale);
    racer->previousVelocity[0] = (f32)((f64)racer->previousVelocity[0] +
                                       (f64)racer->gravity.acceleration[0] * rearGravityScale);
    racer->previousVelocity[1] = (f32)((f64)racer->previousVelocity[1] +
                                       (f64)racer->gravity.acceleration[1] * rearGravityScale);
    racer->previousVelocity[2] = (f32)((f64)racer->previousVelocity[2] +
                                       (f64)racer->gravity.acceleration[2] * rearGravityScale);
    direction[0] =
        racer->chassisEndpoints[0][0] - racer->upVector[0] * racer->pModelRoot->movementProbeRadius;
    direction[1] =
        racer->chassisEndpoints[0][1] - racer->upVector[1] * racer->pModelRoot->movementProbeRadius;
    direction[2] =
        racer->chassisEndpoints[0][2] - racer->upVector[2] * racer->pModelRoot->movementProbeRadius;
    response[0] =
        racer->chassisEndpoints[1][0] - racer->upVector[0] * racer->pModelRoot->rearRenderHeight;
    response[1] =
        racer->chassisEndpoints[1][1] - racer->upVector[1] * racer->pModelRoot->rearRenderHeight;
    response[2] =
        racer->chassisEndpoints[1][2] - racer->upVector[2] * racer->pModelRoot->rearRenderHeight;
    racer->weaponAimDirection[0] = direction[0] - response[0];
    racer->weaponAimDirection[1] = direction[1] - response[1];
    racer->weaponAimDirection[2] = direction[2] - response[2];
    racer->weaponAimDirection[0] = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
    racer->weaponAimDirection[1] = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
    racer->weaponAimDirection[2] = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
    NormalizeVectorComponentsUnchecked(&racer->weaponAimDirection[0],
                                       &racer->weaponAimDirection[1],
                                       &racer->weaponAimDirection[2]);
    CrossProductWithXAxisFallback(
        racer->weaponAimDirection, racer->upVector, racer->lateralDirection);
    NormalizeVectorComponentsUnchecked(
        &racer->lateralDirection[0], &racer->lateralDirection[1], &racer->lateralDirection[2]);
    if (racer->steeringDisruption != 0) {
        racer->steeringDisruption -= STEERING_DISRUPTION_DECAY;
    }
    response[0] = racer->upVector[0];
    response[1] = racer->upVector[1];
    response[2] = racer->upVector[2];
    NormalizeVectorComponentsUnchecked(&response[0], &response[1], &response[2]);
    memcpy(secondaryPreviousPosition, racer->secondaryChassisPoints[1], sizeof(f32) * 3);
    direction[0] = (racer->secondaryChassisPoints[1][0] - racer->chassisEndpoints[1][0]) +
                   racer->secondaryPointVelocities[1][0];
    direction[1] = (racer->secondaryChassisPoints[1][1] - racer->chassisEndpoints[1][1]) +
                   racer->secondaryPointVelocities[1][1];
    direction[2] = (racer->secondaryChassisPoints[1][2] - racer->chassisEndpoints[1][2]) +
                   racer->secondaryPointVelocities[1][2];
    racer->secondaryChassisPoints[1][0] = (f32)((f64)racer->secondaryChassisPoints[1][0] -
                                                (f64)direction[0] * FRONT_PITCH_GRAVITY_SCALE);
    racer->secondaryChassisPoints[1][1] = (f32)((f64)racer->secondaryChassisPoints[1][1] -
                                                (f64)direction[1] * FRONT_PITCH_GRAVITY_SCALE);
    racer->secondaryChassisPoints[1][2] = (f32)((f64)racer->secondaryChassisPoints[1][2] -
                                                (f64)direction[2] * FRONT_PITCH_GRAVITY_SCALE);
    direction[0] = racer->secondaryChassisPoints[1][0] - racer->chassisEndpoints[1][0];
    direction[1] = racer->secondaryChassisPoints[1][1] - racer->chassisEndpoints[1][1];
    direction[2] = racer->secondaryChassisPoints[1][2] - racer->chassisEndpoints[1][2];
    secondaryHeight = DotProduct3(response, direction);
    if ((f64)secondaryHeight < SECONDARY_POINT_MINIMUM_TEST) {
        secondaryHeight = REAR_SECONDARY_POINT_MINIMUM;
    }
    if (secondaryHeight > SECONDARY_POINT_MAXIMUM) {
        secondaryHeight = SECONDARY_POINT_MAXIMUM;
    }
    racer->secondaryChassisPoints[1][0] =
        racer->chassisEndpoints[1][0] + response[0] * secondaryHeight;
    racer->secondaryChassisPoints[1][1] =
        racer->chassisEndpoints[1][1] + response[1] * secondaryHeight;
    racer->secondaryChassisPoints[1][2] =
        racer->chassisEndpoints[1][2] + response[2] * secondaryHeight;
    racer->secondaryPointVelocities[1][0] =
        racer->secondaryChassisPoints[1][0] - secondaryPreviousPosition[0];
    racer->secondaryPointVelocities[1][1] =
        racer->secondaryChassisPoints[1][1] - secondaryPreviousPosition[1];
    racer->secondaryPointVelocities[1][2] =
        racer->secondaryChassisPoints[1][2] - secondaryPreviousPosition[2];
    response[0] = racer->upVector[0];
    response[1] = racer->upVector[1];
    response[2] = racer->upVector[2];
    NormalizeVectorComponentsUnchecked(&response[0], &response[1], &response[2]);
    memcpy(secondaryPreviousPosition, racer->secondaryChassisPoints[0], sizeof(f32) * 3);
    direction[0] = (racer->secondaryChassisPoints[0][0] - racer->chassisEndpoints[0][0]) +
                   racer->secondaryPointVelocities[0][0];
    direction[1] = (racer->secondaryChassisPoints[0][1] - racer->chassisEndpoints[0][1]) +
                   racer->secondaryPointVelocities[0][1];
    direction[2] = (racer->secondaryChassisPoints[0][2] - racer->chassisEndpoints[0][2]) +
                   racer->secondaryPointVelocities[0][2];
    racer->secondaryChassisPoints[0][0] = (f32)((f64)racer->secondaryChassisPoints[0][0] -
                                                (f64)direction[0] * FRONT_PITCH_GRAVITY_SCALE);
    racer->secondaryChassisPoints[0][1] = (f32)((f64)racer->secondaryChassisPoints[0][1] -
                                                (f64)direction[1] * FRONT_PITCH_GRAVITY_SCALE);
    racer->secondaryChassisPoints[0][2] = (f32)((f64)racer->secondaryChassisPoints[0][2] -
                                                (f64)direction[2] * FRONT_PITCH_GRAVITY_SCALE);
    direction[0] = racer->secondaryChassisPoints[0][0] - racer->chassisEndpoints[0][0];
    direction[1] = racer->secondaryChassisPoints[0][1] - racer->chassisEndpoints[0][1];
    direction[2] = racer->secondaryChassisPoints[0][2] - racer->chassisEndpoints[0][2];
    secondaryHeight = DotProduct3(response, direction);
    if ((f64)secondaryHeight < SECONDARY_POINT_MINIMUM_TEST) {
        secondaryHeight = FRONT_SECONDARY_POINT_MINIMUM;
    }
    if (secondaryHeight > SECONDARY_POINT_MAXIMUM) {
        secondaryHeight = SECONDARY_POINT_MAXIMUM;
    }
    racer->secondaryChassisPoints[0][0] =
        racer->chassisEndpoints[0][0] + response[0] * secondaryHeight;
    racer->secondaryChassisPoints[0][1] =
        racer->chassisEndpoints[0][1] + response[1] * secondaryHeight;
    racer->secondaryChassisPoints[0][2] =
        racer->chassisEndpoints[0][2] + response[2] * secondaryHeight;
    racer->secondaryPointVelocities[0][0] =
        racer->secondaryChassisPoints[0][0] - secondaryPreviousPosition[0];
    racer->secondaryPointVelocities[0][1] =
        racer->secondaryChassisPoints[0][1] - secondaryPreviousPosition[1];
    racer->secondaryPointVelocities[0][2] =
        racer->secondaryChassisPoints[0][2] - secondaryPreviousPosition[2];
    if (!g_nFinishDetectionDisabled) {
        direction[0] =
            racer->chassisEndpoints[0][0] -
            racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][0];
        direction[1] =
            racer->chassisEndpoints[0][1] -
            racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][1];
        direction[2] =
            racer->chassisEndpoints[0][2] -
            racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][2];
        trackDistance = __builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                                        direction[2] * direction[2]);
        if (trackDistance > RECOVERY_TRACK_DISTANCE && !racer->recoveryState) {
            racer->recoveryPortalFlag = 1;
            racer->recoveryState = RACER_RECOVERY_ACTIVE;
            CreateRacerRecoveryPortalPair(racer);
        }
    }
    racer->frameDisplacement[0] = negativeFrontPosition[0] + racer->chassisEndpoints[0][0];
    racer->frameDisplacement[1] = negativeFrontPosition[1] + racer->chassisEndpoints[0][1];
    racer->frameDisplacement[2] = negativeFrontPosition[2] + racer->chassisEndpoints[0][2];
    switch (racer->recoveryState) {
    case RACER_RECOVERY_IDLE:
        if ((racer->rearTrackContact.contactKindMask & RACER_CONTACT_MASK_RECOVERY_PORTAL) ||
            (racer->frontTrackContact.contactKindMask & RACER_CONTACT_MASK_RECOVERY_PORTAL)) {
            racer->recoveryPortalFlag = 1;
            racer->recoveryState = RACER_RECOVERY_ACTIVE;
            CreateRacerRecoveryPortalPair(racer);
        }
        break;
    case RACER_RECOVERY_COMPLETE:
        racer->recoveryPortalFlag = 0;
        racer->recoveryState = RACER_RECOVERY_IDLE;
        break;
    case RACER_RECOVERY_REQUESTED:
        racer->recoveryPortalFlag = 1;
        racer->recoveryState = RACER_RECOVERY_ACTIVE;
        CreateRacerRecoveryPortalPair(racer);
        break;
    }
    if (movementEffectMode) {
        effectAngle = (s16)GenerateBoundedGameRandom(RACER_PARTICLE_RANDOM_RANGE) -
                      RACER_PARTICLE_RANDOM_CENTER;
        BuildZRotationMatrixDegrees(effectRotation, effectAngle);
        memcpy(direction, racer->weaponAimDirection, sizeof(f32) * 3);
        response[0] = -racer->gravity.acceleration[0];
        response[1] = -racer->gravity.acceleration[1];
        response[2] = -racer->gravity.acceleration[2];
        CrossProductWithXAxisFallback(direction, response, auxiliary);
        if ((f64)auxiliary[0] == 0 && (f64)auxiliary[1] == 0 && (f64)auxiliary[2] == 0) {
            direction[0] = (f32)((f64)direction[0] + PARTICLE_DIRECTION_PERTURBATION);
            direction[1] = (f32)((f64)direction[1] + PARTICLE_DIRECTION_PERTURBATION);
            direction[2] = (f32)((f64)direction[2] + PARTICLE_DIRECTION_PERTURBATION);
        }
        BuildDirectionUpOrientationMatrixF(effectOrientation,
                                           direction[0],
                                           direction[1],
                                           direction[2],
                                           response[0],
                                           response[1],
                                           response[2]);
        MultiplyMatrices4x4AliasSafe(effectRotation, effectOrientation, effectRotation);
        TransformPointByAffineMatrix(effectRotation, racer->upVector, response);
        effectSideOffset = (s16)GenerateBoundedGameRandom(RACER_PARTICLE_RANDOM_RANGE) -
                           RACER_PARTICLE_RANDOM_CENTER;
        direction[0] = (f32)(((f64)(racer->chassisEndpoints[1][0] -
                                    racer->upVector[0] * racer->pModelRoot->rearRenderHeight) -
                              (f64)racer->weaponAimDirection[0] * PARTICLE_REAR_OFFSET) +
                             (f64)(racer->lateralDirection[0] * effectSideOffset));
        direction[1] = (f32)(((f64)(racer->chassisEndpoints[1][1] -
                                    racer->upVector[1] * racer->pModelRoot->rearRenderHeight) -
                              (f64)racer->weaponAimDirection[1] * PARTICLE_REAR_OFFSET) +
                             (f64)(racer->lateralDirection[1] * effectSideOffset));
        direction[2] = (f32)(((f64)(racer->chassisEndpoints[1][2] -
                                    racer->upVector[2] * racer->pModelRoot->rearRenderHeight) -
                              (f64)racer->weaponAimDirection[2] * PARTICLE_REAR_OFFSET) +
                             (f64)(racer->lateralDirection[2] * effectSideOffset));
        response[0] =
            (f32)((f64)racer->previousVelocity[0] + (f64)response[0] * PARTICLE_UP_VELOCITY);
        response[1] =
            (f32)((f64)racer->previousVelocity[1] + (f64)response[1] * PARTICLE_UP_VELOCITY);
        response[2] =
            (f32)((f64)racer->previousVelocity[2] + (f64)response[2] * PARTICLE_UP_VELOCITY);
        auxiliary[0] = racer->gravity.acceleration[0] * PARTICLE_GRAVITY_SCALE;
        auxiliary[1] = racer->gravity.acceleration[1] * PARTICLE_GRAVITY_SCALE;
        auxiliary[2] = racer->gravity.acceleration[2] * PARTICLE_GRAVITY_SCALE;
        EmitRacerTriangleParticle(
            racer->particleEmitter, direction, response, auxiliary, movementEffectMode);
    }
    racer->nearbyPickupCount = 0;
}
