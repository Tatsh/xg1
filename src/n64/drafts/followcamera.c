#include "followcamera.h"

#include "memory.h"

/*
 * @ghidraAddress USA: 0x800a2e38
 * @stub
 * Layouts, camera state identities, and compilation-unit details remain incomplete.
 */
void UpdateRacerFollowCamera(RacerCameraState *camera, s32 reset) {
    RaceViewportCameraCandidate *state = (RaceViewportCameraCandidate *)camera;
    RacerPhysicsStateCandidate *racer = state->racer;
    f32 displacement[3];
    f32 oldEye[3];
    f32 desiredEye[3];
    f32 desiredTarget[3];
    f32 eyeDelta[3];
    f32 direction[3];
    f32 desiredUp[3];
    RacerMovementContactCandidate movementContact;
    f32 previousEye[3];
    f32 heightOffset[3];
    TrackPathProbeCandidate *probe;
    f32 lookDistance;
    f32 contactSpeed;
    s32 mode = racer->cameraMode;
    s32 racerIndex;
    s32 i;
    f32 distanceScale;
    f32 heightScale;
    f32 upOffsetX;
    f32 upOffsetY;
    f32 upOffsetZ;
    f32 targetX;
    f32 targetY;
    f32 targetZ;
    f32 eyeStepX;
    f32 eyeStepY;
    f32 eyeStepZ;
    f64 spring;
    s32 branchChanged = 0;
    s32 cameraBranch;
    s32 racerBranch;
    s32 cameraAttribute;
    s32 racerAttribute;
    s32 alternateCameraAttribute;
    s32 alternateRacerAttribute;

    for (i = 0; i < g_nCollisionRacerLimit; ++i) {
        if (state->racerLabelNear[i] ||
            (state->racerLabelInView[i] && state->racerLabelVisibleTicks[i] > 0)) {
            state->racerLabelHiddenTicks[i] = 0;
            ++state->racerLabelVisibleTicks[i];
            if (g_nFinishDetectionDisabled ||
                state->racerLabelVisibleTicks[i] < CAMERA_LABEL_VISIBLE_TICK_LIMIT) {
                if (CAMERA_LABEL_MAXIMUM_OPACITY - state->racerLabelOpacity[i] <
                    CAMERA_LABEL_OPACITY_STEP) {
                    state->racerLabelOpacity[i] = CAMERA_LABEL_MAXIMUM_OPACITY;
                } else {
                    state->racerLabelOpacity[i] += CAMERA_LABEL_OPACITY_STEP;
                }
            } else {
                if (state->racerLabelOpacity[i] < CAMERA_LABEL_OPACITY_STEP) {
                    state->racerLabelOpacity[i] = 0;
                } else {
                    state->racerLabelOpacity[i] -= CAMERA_LABEL_OPACITY_STEP;
                }
            }
        } else {
            if (state->racerLabelHiddenTicks[i] < CAMERA_LABEL_HIDDEN_TICK_LIMIT) {
                ++state->racerLabelHiddenTicks[i];
                if ((u32)(state->racerLabelVisibleTicks[i] - 1) <
                    CAMERA_LABEL_VISIBLE_TICK_LIMIT - 1) {
                    --state->racerLabelVisibleTicks[i];
                }
                if (state->racerLabelOpacity[i] < CAMERA_LABEL_OPACITY_STEP) {
                    state->racerLabelOpacity[i] = 0;
                } else {
                    state->racerLabelOpacity[i] -= CAMERA_LABEL_OPACITY_STEP;
                }
            } else {
                ++state->racerLabelHiddenTicks[i];
                state->racerLabelVisibleTicks[i] = 0;
                state->racerLabelOpacity[i] = 0;
            }
        }
    }
    racerIndex = racer->soundRacerIndex;
    if (racerIndex < g_nRaceLocalPlayerCount &&
        (g_adRacerControlInputs[racerIndex].button &
         g_adRacerInputMappings[racerIndex].racerLabelDisplayMask)) {
        for (i = 0; i < g_nCollisionRacerLimit; ++i) {
            state->racerLabelVisibleTicks[i] = 1;
            state->racerLabelHiddenTicks[i] = 0;
        }
    }
    if (racer->finishState) {
        state->frameDisplacement[0] = 0;
        state->frameDisplacement[1] = 0;
        state->frameDisplacement[2] = 0;
        return;
    }
    previousEye[0] = -state->view.eyePosition[0];
    previousEye[1] = -state->view.eyePosition[1];
    previousEye[2] = -state->view.eyePosition[2];
    if (racer->recoveryPortalFlag) {
        mode = CAMERA_RECOVERY_PORTAL_MODE;
    }
    switch (mode) {
    case CAMERA_CHASE_MODE:
    case CAMERA_EXTENDED_CHASE_MODE:
        if (mode == CAMERA_EXTENDED_CHASE_MODE) {
            distanceScale = EXTENDED_CHASE_CAMERA_DISTANCE_SCALE;
            heightScale = EXTENDED_CHASE_CAMERA_HEIGHT_SCALE;
        } else {
            distanceScale = heightScale = CHASE_CAMERA_UNIT_SCALE;
        }
        oldEye[0] = state->view.eyePosition[0];
        oldEye[1] = state->view.eyePosition[1];
        oldEye[2] = state->view.eyePosition[2];
        desiredTarget[0] = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
        desiredTarget[1] = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
        desiredTarget[2] = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
        desiredEye[0] = racer->upVector[0];
        desiredEye[1] = racer->upVector[1];
        desiredEye[2] = racer->upVector[2];
        CrossProductWithXAxisFallback(desiredTarget, desiredEye, eyeDelta);
        desiredTarget[0] = state->view.targetPosition[0] - state->view.eyePosition[0];
        desiredTarget[1] = state->view.targetPosition[1] - state->view.eyePosition[1];
        desiredTarget[2] = state->view.targetPosition[2] - state->view.eyePosition[2];
        CrossProductWithXAxisFallback(eyeDelta, desiredTarget, desiredUp);
        NormalizeVectorComponentsUnchecked(&desiredUp[0], &desiredUp[1], &desiredUp[2]);
        state->view.upVector[0] =
            (f32)((f64)state->view.upVector[0] +
                  (f64)(desiredUp[0] - racer->gravity.acceleration[0] * CHASE_CAMERA_GRAVITY_SCALE -
                        state->view.upVector[0]) *
                      CHASE_CAMERA_UP_RESPONSE);
        state->view.upVector[1] =
            (f32)((f64)state->view.upVector[1] +
                  (f64)(desiredUp[1] - racer->gravity.acceleration[1] * CHASE_CAMERA_GRAVITY_SCALE -
                        state->view.upVector[1]) *
                      CHASE_CAMERA_UP_RESPONSE);
        state->view.upVector[2] =
            (f32)((f64)state->view.upVector[2] +
                  (f64)(desiredUp[2] - racer->gravity.acceleration[2] * CHASE_CAMERA_GRAVITY_SCALE -
                        state->view.upVector[2]) *
                      CHASE_CAMERA_UP_RESPONSE);
        eyeDelta[0] = state->view.upVector[0];
        eyeDelta[1] = state->view.upVector[1];
        eyeDelta[2] = state->view.upVector[2];
        CrossProductWithXAxisFallback(desiredTarget, eyeDelta, direction);
        NormalizeVectorComponentsUnchecked(&eyeDelta[0], &eyeDelta[1], &eyeDelta[2]);
        NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
        lookDistance = DotProduct3(direction, desiredUp);
        state->view.targetPosition[0] =
            (racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0]) *
                CHASE_CAMERA_TARGET_CHASSIS_FRACTION +
            racer->chassisEndpoints[1][0] + eyeDelta[0] * CHASE_CAMERA_TARGET_HEIGHT -
            direction[0] * lookDistance * CHASE_CAMERA_TARGET_ROLL_SCALE;
        state->view.targetPosition[1] =
            (racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1]) *
                CHASE_CAMERA_TARGET_CHASSIS_FRACTION +
            racer->chassisEndpoints[1][1] + eyeDelta[1] * CHASE_CAMERA_TARGET_HEIGHT -
            direction[1] * lookDistance * CHASE_CAMERA_TARGET_ROLL_SCALE;
        state->view.targetPosition[2] =
            (racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2]) *
                CHASE_CAMERA_TARGET_CHASSIS_FRACTION +
            racer->chassisEndpoints[1][2] + eyeDelta[2] * CHASE_CAMERA_TARGET_HEIGHT -
            direction[2] * lookDistance * CHASE_CAMERA_TARGET_ROLL_SCALE;
        direction[0] = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
        direction[1] = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
        direction[2] = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
        if (direction[0] != 0 || direction[1] != 0 || direction[2] != 0) {
            NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
        }
        if (!g_nFinishDetectionDisabled) {
            lookDistance =
                (f32)((f64)DotProduct3(direction,
                                       racer->trackProbe.path
                                           .sampleDirections[racer->trackProbe.path.activeSample]) -
                      CHASE_CAMERA_MINIMUM_FORWARD_PROJECTION);
            if (lookDistance < 0) {
                direction[0] += racer->trackProbe.path
                                    .sampleDirections[racer->trackProbe.path.activeSample][0] *
                                -lookDistance;
                direction[1] += racer->trackProbe.path
                                    .sampleDirections[racer->trackProbe.path.activeSample][1] *
                                -lookDistance;
                direction[2] += racer->trackProbe.path
                                    .sampleDirections[racer->trackProbe.path.activeSample][2] *
                                -lookDistance;
            }
            NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
        }
        BuildFixedOrientationFromDirectionAndUp(&racer->cameraOrientation,
                                                direction[0],
                                                direction[1],
                                                direction[2],
                                                state->view.upVector[0],
                                                state->view.upVector[1],
                                                state->view.upVector[2]);
        switch (g_abCameraViewportKinds[g_nSplitScreenLayout][racer->soundRacerIndex]) {
        case CAMERA_VIEWPORT_FULL:
            heightScale *= CHASE_CAMERA_FULL_HEIGHT;
            distanceScale *= CHASE_CAMERA_FULL_DISTANCE;
            guMtxXFML((u32 *)&racer->cameraOrientation,
                      0,
                      heightScale,
                      distanceScale,
                      &heightOffset[0],
                      &heightOffset[1],
                      &heightOffset[2]);
            break;
        case CAMERA_VIEWPORT_HORIZONTAL_HALF:
            if (g_nFinishDetectionDisabled &&
                g_nLoadedRaceTrackIndex != RACER_ALTERNATE_MOVEMENT_SCENE) {
                heightScale *= CHASE_CAMERA_HORIZONTAL_RACE_HEIGHT;
                distanceScale *= CHASE_CAMERA_HORIZONTAL_RACE_DISTANCE;
            } else {
                heightScale *= CHASE_CAMERA_HALF_MENU_HEIGHT;
                distanceScale *= CHASE_CAMERA_HALF_MENU_DISTANCE;
            }
            guMtxXFML((u32 *)&racer->cameraOrientation,
                      0,
                      heightScale,
                      distanceScale,
                      &heightOffset[0],
                      &heightOffset[1],
                      &heightOffset[2]);
            break;
        case CAMERA_VIEWPORT_VERTICAL_HALF:
            if (g_nFinishDetectionDisabled &&
                g_nLoadedRaceTrackIndex != RACER_ALTERNATE_MOVEMENT_SCENE) {
                heightScale *= CHASE_CAMERA_VERTICAL_RACE_HEIGHT;
                distanceScale *= CHASE_CAMERA_VERTICAL_RACE_DISTANCE;
            } else {
                heightScale *= CHASE_CAMERA_VERTICAL_MENU_HEIGHT;
                distanceScale *= CHASE_CAMERA_VERTICAL_MENU_DISTANCE;
            }
            guMtxXFML((u32 *)&racer->cameraOrientation,
                      0,
                      heightScale,
                      distanceScale,
                      &heightOffset[0],
                      &heightOffset[1],
                      &heightOffset[2]);
            break;
        case CAMERA_VIEWPORT_QUARTER:
            if (g_nFinishDetectionDisabled &&
                g_nLoadedRaceTrackIndex != RACER_ALTERNATE_MOVEMENT_SCENE) {
                heightScale *= CHASE_CAMERA_QUARTER_RACE_HEIGHT;
                distanceScale *= CHASE_CAMERA_QUARTER_RACE_DISTANCE;
            } else {
                heightScale *= CHASE_CAMERA_HALF_MENU_HEIGHT;
                distanceScale *= CHASE_CAMERA_HALF_MENU_DISTANCE;
            }
            guMtxXFML((u32 *)&racer->cameraOrientation,
                      0,
                      heightScale,
                      distanceScale,
                      &heightOffset[0],
                      &heightOffset[1],
                      &heightOffset[2]);
            break;
        }
        desiredTarget[0] = state->view.targetPosition[0] - state->view.eyePosition[0];
        desiredTarget[1] = state->view.targetPosition[1] - state->view.eyePosition[1];
        desiredTarget[2] = state->view.targetPosition[2] - state->view.eyePosition[2];
        NormalizeVectorComponentsUnchecked(&desiredTarget[0], &desiredTarget[1], &desiredTarget[2]);
        desiredEye[0] =
            (state->view.targetPosition[0] + heightOffset[0]) - state->view.eyePosition[0];
        desiredEye[1] =
            (state->view.targetPosition[1] + heightOffset[1]) - state->view.eyePosition[1];
        desiredEye[2] =
            (state->view.targetPosition[2] + heightOffset[2]) - state->view.eyePosition[2];
        DotProduct3(desiredEye, desiredTarget);
        if (!g_nFinishDetectionDisabled ||
            g_nLoadedRaceTrackIndex == RACER_ALTERNATE_MOVEMENT_SCENE) {
            displacement[0] =
                (state->view.targetPosition[0] + heightOffset[0]) - state->view.eyePosition[0];
            displacement[1] =
                (state->view.targetPosition[1] + heightOffset[1]) - state->view.eyePosition[1];
            displacement[2] =
                (state->view.targetPosition[2] + heightOffset[2]) - state->view.eyePosition[2];
            memcpy(eyeDelta, displacement, sizeof(displacement));
            lookDistance = __builtin_sqrtf(displacement[0] * displacement[0] +
                                           displacement[1] * displacement[1] +
                                           displacement[2] * displacement[2]);
            eyeDelta[0] /= lookDistance;
            eyeDelta[1] /= lookDistance;
            eyeDelta[2] /= lookDistance;
            spring = CHASE_CAMERA_RACE_SPRING;
        } else {
            displacement[0] =
                (state->view.targetPosition[0] + heightOffset[0]) - state->view.eyePosition[0];
            displacement[1] =
                (state->view.targetPosition[1] + heightOffset[1]) - state->view.eyePosition[1];
            displacement[2] =
                (state->view.targetPosition[2] + heightOffset[2]) - state->view.eyePosition[2];
            memcpy(eyeDelta, displacement, sizeof(displacement));
            lookDistance = __builtin_sqrtf(displacement[0] * displacement[0] +
                                           displacement[1] * displacement[1] +
                                           displacement[2] * displacement[2]);
            eyeDelta[0] /= lookDistance;
            eyeDelta[1] /= lookDistance;
            eyeDelta[2] /= lookDistance;
            spring = CHASE_CAMERA_MENU_SPRING;
        }
        state->eyeVelocity[0] = (f32)((f64)state->eyeVelocity[0] + (f64)displacement[0] * spring);
        state->eyeVelocity[1] = (f32)((f64)state->eyeVelocity[1] + (f64)displacement[1] * spring);
        state->eyeVelocity[2] = (f32)((f64)state->eyeVelocity[2] + (f64)displacement[2] * spring);
        state->view.eyePosition[0] += state->eyeVelocity[0];
        state->view.eyePosition[1] += state->eyeVelocity[1];
        state->view.eyePosition[2] += state->eyeVelocity[2];
        state->eyeVelocity[0] = (f32)((f64)state->eyeVelocity[0] * CHASE_CAMERA_VELOCITY_DAMPING);
        state->eyeVelocity[1] = (f32)((f64)state->eyeVelocity[1] * CHASE_CAMERA_VELOCITY_DAMPING);
        state->eyeVelocity[2] = (f32)((f64)state->eyeVelocity[2] * CHASE_CAMERA_VELOCITY_DAMPING);
        state->eyeVelocity[0] =
            (f32)((f64)state->eyeVelocity[0] +
                  ((f64)state->racer->velocity[0] -
                   (f64)state->eyeVelocity[0] * CHASE_CAMERA_VELOCITY_FOLLOW_SCALE) *
                      CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE);
        state->eyeVelocity[1] =
            (f32)((f64)state->eyeVelocity[1] +
                  ((f64)state->racer->velocity[1] -
                   (f64)state->eyeVelocity[1] * CHASE_CAMERA_VELOCITY_FOLLOW_SCALE) *
                      CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE);
        state->eyeVelocity[2] =
            (f32)((f64)state->eyeVelocity[2] +
                  ((f64)state->racer->velocity[2] -
                   (f64)state->eyeVelocity[2] * CHASE_CAMERA_VELOCITY_FOLLOW_SCALE) *
                      CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE);
        if (reset) {
            state->view.eyePosition[0] = state->view.targetPosition[0] + heightOffset[0];
            state->view.eyePosition[1] = state->view.targetPosition[1] + heightOffset[1];
            state->view.eyePosition[2] = state->view.targetPosition[2] + heightOffset[2];
            state->eyeVelocity[0] = 0;
            state->eyeVelocity[1] = 0;
            state->eyeVelocity[2] = 0;
        }
        desiredTarget[0] = state->view.eyePosition[0] - state->view.targetPosition[0];
        desiredTarget[1] = state->view.eyePosition[1] - state->view.targetPosition[1];
        desiredTarget[2] = state->view.eyePosition[2] - state->view.targetPosition[2];
        lookDistance = __builtin_sqrtf(desiredTarget[0] * desiredTarget[0] +
                                       desiredTarget[1] * desiredTarget[1] +
                                       desiredTarget[2] * desiredTarget[2]);
        NormalizeVectorComponentsUnchecked(&desiredTarget[0], &desiredTarget[1], &desiredTarget[2]);
        if (lookDistance < CHASE_CAMERA_MINIMUM_DISTANCE) {
            state->view.eyePosition[0] =
                state->view.targetPosition[0] + desiredTarget[0] * CHASE_CAMERA_MINIMUM_DISTANCE;
            state->view.eyePosition[1] =
                state->view.targetPosition[1] + desiredTarget[1] * CHASE_CAMERA_MINIMUM_DISTANCE;
            state->view.eyePosition[2] =
                state->view.targetPosition[2] + desiredTarget[2] * CHASE_CAMERA_MINIMUM_DISTANCE;
        }
        desiredEye[0] = state->view.eyePosition[0];
        desiredEye[1] = state->view.eyePosition[1];
        desiredEye[2] = state->view.eyePosition[2];
        ResolveTrackPathProbeBranches(&state->pathTracking, desiredEye, desiredTarget);
        cameraBranch = state->pathTracking.activeSample;
        racerBranch = racer->trackProbe.path.activeSample;
        cameraAttribute = (s16)state->pathTracking.branchAttributes[cameraBranch];
        racerAttribute = (s16)racer->trackProbe.path.branchAttributes[racerBranch];
        if (cameraAttribute != racerAttribute) {
            alternateCameraAttribute = (s16)state->pathTracking.branchAttributes[cameraBranch ^ 1];
            alternateRacerAttribute = (s16)racer->trackProbe.path.branchAttributes[racerBranch ^ 1];
            if (state->pathTracking.nodeIndices[cameraBranch ^ 1] == CAMERA_MISSING_PATH_NODE) {
                alternateCameraAttribute = CAMERA_MISSING_BRANCH_ATTRIBUTE;
            }
            if (racer->trackProbe.path.nodeIndices[racerBranch ^ 1] == CAMERA_MISSING_PATH_NODE) {
                alternateRacerAttribute = RACER_MISSING_BRANCH_ATTRIBUTE;
            }
            if (cameraAttribute != alternateRacerAttribute &&
                alternateCameraAttribute != racerAttribute &&
                alternateCameraAttribute != alternateRacerAttribute) {
                branchChanged = 1;
                state->view.eyePosition[0] = state->view.targetPosition[0] + heightOffset[0];
                state->view.eyePosition[1] = state->view.targetPosition[1] + heightOffset[1];
                state->view.eyePosition[2] = state->view.targetPosition[2] + heightOffset[2];
                state->pathTracking = racer->trackProbe.path;
            }
        }
        InterpolateTrackFogAtCamera(state);
        desiredEye[0] = racer->position[0] - state->view.eyePosition[0];
        desiredEye[1] = racer->position[1] - state->view.eyePosition[1];
        desiredEye[2] = racer->position[2] - state->view.eyePosition[2];
        lookDistance =
            __builtin_sqrtf(desiredEye[0] * desiredEye[0] + desiredEye[1] * desiredEye[1] +
                            desiredEye[2] * desiredEye[2]);
        if (!reset && !branchChanged && lookDistance < CHASE_CAMERA_COLLISION_RANGE) {
            desiredEye[0] = state->view.eyePosition[0];
            desiredEye[1] = state->view.eyePosition[1];
            desiredEye[2] = state->view.eyePosition[2];
            RunActiveTrackMovementProbe(
                oldEye, desiredEye, CAMERA_MOVEMENT_PROBE_RADIUS, &movementContact);
            desiredEye[0] = desiredEye[0] - state->view.eyePosition[0];
            desiredEye[1] = desiredEye[1] - state->view.eyePosition[1];
            desiredEye[2] = desiredEye[2] - state->view.eyePosition[2];
            lookDistance =
                __builtin_sqrtf(desiredEye[0] * desiredEye[0] + desiredEye[1] * desiredEye[1] +
                                desiredEye[2] * desiredEye[2]);
            if (lookDistance < CHASE_CAMERA_MAXIMUM_CORRECTION) {
                state->eyeVelocity[0] += desiredEye[0];
                state->eyeVelocity[1] += desiredEye[1];
                state->eyeVelocity[2] += desiredEye[2];
                state->view.eyePosition[0] += desiredEye[0];
                state->view.eyePosition[1] += desiredEye[1];
                state->view.eyePosition[2] += desiredEye[2];
            }
        }
        break;
    case CAMERA_ALTERNATE_CHASE_MODE:
        oldEye[0] = state->view.eyePosition[0];
        oldEye[1] = state->view.eyePosition[1];
        oldEye[2] = state->view.eyePosition[2];
        desiredTarget[0] = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
        desiredTarget[1] = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
        desiredTarget[2] = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
        desiredEye[0] = racer->upVector[0];
        desiredEye[1] = racer->upVector[1];
        desiredEye[2] = racer->upVector[2];
        CrossProductWithXAxisFallback(desiredTarget, desiredEye, eyeDelta);
        desiredTarget[0] = state->view.targetPosition[0] - state->view.eyePosition[0];
        desiredTarget[1] = state->view.targetPosition[1] - state->view.eyePosition[1];
        desiredTarget[2] = state->view.targetPosition[2] - state->view.eyePosition[2];
        CrossProductWithXAxisFallback(eyeDelta, desiredTarget, desiredUp);
        NormalizeVectorComponentsUnchecked(&desiredUp[0], &desiredUp[1], &desiredUp[2]);
        state->view.upVector[0] =
            (f32)((f64)state->view.upVector[0] +
                  (f64)(desiredUp[0] -
                        racer->gravity.acceleration[0] * ALTERNATE_CHASE_CAMERA_GRAVITY_SCALE -
                        state->view.upVector[0]) *
                      ALTERNATE_CHASE_CAMERA_UP_RESPONSE);
        state->view.upVector[1] =
            (f32)((f64)state->view.upVector[1] +
                  (f64)(desiredUp[1] -
                        racer->gravity.acceleration[1] * ALTERNATE_CHASE_CAMERA_GRAVITY_SCALE -
                        state->view.upVector[1]) *
                      ALTERNATE_CHASE_CAMERA_UP_RESPONSE);
        state->view.upVector[2] =
            (f32)((f64)state->view.upVector[2] +
                  (f64)(desiredUp[2] -
                        racer->gravity.acceleration[2] * ALTERNATE_CHASE_CAMERA_GRAVITY_SCALE -
                        state->view.upVector[2]) *
                      ALTERNATE_CHASE_CAMERA_UP_RESPONSE);
        eyeDelta[0] = state->view.upVector[0];
        eyeDelta[1] = state->view.upVector[1];
        eyeDelta[2] = state->view.upVector[2];
        CrossProductWithXAxisFallback(desiredTarget, eyeDelta, direction);
        NormalizeVectorComponentsUnchecked(&eyeDelta[0], &eyeDelta[1], &eyeDelta[2]);
        NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
        lookDistance = DotProduct3(direction, desiredUp);
        state->view.targetPosition[0] =
            (racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0]) *
                ALTERNATE_CHASE_CAMERA_TARGET_CHASSIS_FRACTION +
            racer->chassisEndpoints[1][0] + eyeDelta[0] * ALTERNATE_CHASE_CAMERA_TARGET_HEIGHT -
            direction[0] * lookDistance * ALTERNATE_CHASE_CAMERA_TARGET_ROLL_SCALE;
        state->view.targetPosition[1] =
            (racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1]) *
                ALTERNATE_CHASE_CAMERA_TARGET_CHASSIS_FRACTION +
            racer->chassisEndpoints[1][1] + eyeDelta[1] * ALTERNATE_CHASE_CAMERA_TARGET_HEIGHT -
            direction[1] * lookDistance * ALTERNATE_CHASE_CAMERA_TARGET_ROLL_SCALE;
        state->view.targetPosition[2] =
            (racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2]) *
                ALTERNATE_CHASE_CAMERA_TARGET_CHASSIS_FRACTION +
            racer->chassisEndpoints[1][2] + eyeDelta[2] * ALTERNATE_CHASE_CAMERA_TARGET_HEIGHT -
            direction[2] * lookDistance * ALTERNATE_CHASE_CAMERA_TARGET_ROLL_SCALE;
        direction[0] = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
        direction[1] = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
        direction[2] = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
        if (direction[0] != 0 || direction[1] != 0 || direction[2] != 0) {
            NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
        }
        if (!g_nFinishDetectionDisabled) {
            lookDistance =
                (f32)((f64)DotProduct3(direction,
                                       racer->trackProbe.path
                                           .sampleDirections[racer->trackProbe.path.activeSample]) -
                      ALTERNATE_CHASE_CAMERA_MINIMUM_FORWARD_PROJECTION);
            if (lookDistance < 0) {
                direction[0] += racer->trackProbe.path
                                    .sampleDirections[racer->trackProbe.path.activeSample][0] *
                                -lookDistance;
                direction[1] += racer->trackProbe.path
                                    .sampleDirections[racer->trackProbe.path.activeSample][1] *
                                -lookDistance;
                direction[2] += racer->trackProbe.path
                                    .sampleDirections[racer->trackProbe.path.activeSample][2] *
                                -lookDistance;
            }
            NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
        }
        BuildFixedOrientationFromDirectionAndUp(&racer->cameraOrientation,
                                                direction[0],
                                                direction[1],
                                                direction[2],
                                                state->view.upVector[0],
                                                state->view.upVector[1],
                                                state->view.upVector[2]);
        switch (g_abCameraViewportKinds[g_nSplitScreenLayout][racer->soundRacerIndex]) {
        case CAMERA_VIEWPORT_FULL:
            guMtxXFML((u32 *)&racer->cameraOrientation,
                      0,
                      CHASE_CAMERA_FULL_HEIGHT,
                      CHASE_CAMERA_FULL_DISTANCE,
                      &heightOffset[0],
                      &heightOffset[1],
                      &heightOffset[2]);
            break;
        case CAMERA_VIEWPORT_HORIZONTAL_HALF:
            if (g_nFinishDetectionDisabled &&
                g_nLoadedRaceTrackIndex != RACER_ALTERNATE_MOVEMENT_SCENE) {
                guMtxXFML((u32 *)&racer->cameraOrientation,
                          0,
                          CHASE_CAMERA_HORIZONTAL_RACE_HEIGHT,
                          CHASE_CAMERA_HORIZONTAL_RACE_DISTANCE,
                          &heightOffset[0],
                          &heightOffset[1],
                          &heightOffset[2]);
            } else {
                guMtxXFML((u32 *)&racer->cameraOrientation,
                          0,
                          CHASE_CAMERA_HALF_MENU_HEIGHT,
                          CHASE_CAMERA_HALF_MENU_DISTANCE,
                          &heightOffset[0],
                          &heightOffset[1],
                          &heightOffset[2]);
            }
            break;
        case CAMERA_VIEWPORT_VERTICAL_HALF:
            if (g_nFinishDetectionDisabled &&
                g_nLoadedRaceTrackIndex != RACER_ALTERNATE_MOVEMENT_SCENE) {
                guMtxXFML((u32 *)&racer->cameraOrientation,
                          0,
                          CHASE_CAMERA_VERTICAL_RACE_HEIGHT,
                          CHASE_CAMERA_VERTICAL_RACE_DISTANCE,
                          &heightOffset[0],
                          &heightOffset[1],
                          &heightOffset[2]);
            } else {
                guMtxXFML((u32 *)&racer->cameraOrientation,
                          0,
                          CHASE_CAMERA_FULL_HEIGHT,
                          CHASE_CAMERA_FULL_DISTANCE,
                          &heightOffset[0],
                          &heightOffset[1],
                          &heightOffset[2]);
            }
            break;
        case CAMERA_VIEWPORT_QUARTER:
            if (g_nFinishDetectionDisabled &&
                g_nLoadedRaceTrackIndex != RACER_ALTERNATE_MOVEMENT_SCENE) {
                guMtxXFML((u32 *)&racer->cameraOrientation,
                          0,
                          CHASE_CAMERA_VERTICAL_RACE_HEIGHT,
                          CHASE_CAMERA_VERTICAL_RACE_DISTANCE,
                          &heightOffset[0],
                          &heightOffset[1],
                          &heightOffset[2]);
            } else {
                guMtxXFML((u32 *)&racer->cameraOrientation,
                          0,
                          CHASE_CAMERA_HALF_MENU_HEIGHT,
                          CHASE_CAMERA_HALF_MENU_DISTANCE,
                          &heightOffset[0],
                          &heightOffset[1],
                          &heightOffset[2]);
            }
            break;
        }
        desiredTarget[0] = state->view.targetPosition[0] - state->view.eyePosition[0];
        desiredTarget[1] = state->view.targetPosition[1] - state->view.eyePosition[1];
        desiredTarget[2] = state->view.targetPosition[2] - state->view.eyePosition[2];
        NormalizeVectorComponentsUnchecked(&desiredTarget[0], &desiredTarget[1], &desiredTarget[2]);
        desiredEye[0] =
            (state->view.targetPosition[0] + heightOffset[0]) - state->view.eyePosition[0];
        desiredEye[1] =
            (state->view.targetPosition[1] + heightOffset[1]) - state->view.eyePosition[1];
        desiredEye[2] =
            (state->view.targetPosition[2] + heightOffset[2]) - state->view.eyePosition[2];
        DotProduct3(desiredEye, desiredTarget);
        displacement[0] =
            (state->view.targetPosition[0] + heightOffset[0]) - state->view.eyePosition[0];
        displacement[1] =
            (state->view.targetPosition[1] + heightOffset[1]) - state->view.eyePosition[1];
        displacement[2] =
            (state->view.targetPosition[2] + heightOffset[2]) - state->view.eyePosition[2];
        memcpy(eyeDelta, displacement, sizeof(displacement));
        lookDistance =
            __builtin_sqrtf(displacement[0] * displacement[0] + displacement[1] * displacement[1] +
                            displacement[2] * displacement[2]);
        eyeDelta[0] /= lookDistance;
        eyeDelta[1] /= lookDistance;
        eyeDelta[2] /= lookDistance;
        spring = ALTERNATE_CHASE_CAMERA_SPRING;
        state->eyeVelocity[0] = (f32)((f64)state->eyeVelocity[0] + (f64)displacement[0] * spring);
        state->eyeVelocity[1] = (f32)((f64)state->eyeVelocity[1] + (f64)displacement[1] * spring);
        state->eyeVelocity[2] = (f32)((f64)state->eyeVelocity[2] + (f64)displacement[2] * spring);
        state->view.eyePosition[0] += state->eyeVelocity[0];
        state->view.eyePosition[1] += state->eyeVelocity[1];
        state->view.eyePosition[2] += state->eyeVelocity[2];
        state->eyeVelocity[0] =
            (f32)((f64)state->eyeVelocity[0] * ALTERNATE_CHASE_CAMERA_VELOCITY_DAMPING);
        state->eyeVelocity[1] =
            (f32)((f64)state->eyeVelocity[1] * ALTERNATE_CHASE_CAMERA_VELOCITY_DAMPING);
        state->eyeVelocity[2] =
            (f32)((f64)state->eyeVelocity[2] * ALTERNATE_CHASE_CAMERA_VELOCITY_DAMPING);
        state->eyeVelocity[0] =
            (f32)((f64)state->eyeVelocity[0] +
                  ((f64)state->racer->velocity[0] -
                   (f64)state->eyeVelocity[0] * ALTERNATE_CHASE_CAMERA_VELOCITY_FOLLOW_SCALE) *
                      ALTERNATE_CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE);
        state->eyeVelocity[1] =
            (f32)((f64)state->eyeVelocity[1] +
                  ((f64)state->racer->velocity[1] -
                   (f64)state->eyeVelocity[1] * ALTERNATE_CHASE_CAMERA_VELOCITY_FOLLOW_SCALE) *
                      ALTERNATE_CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE);
        state->eyeVelocity[2] =
            (f32)((f64)state->eyeVelocity[2] +
                  ((f64)state->racer->velocity[2] -
                   (f64)state->eyeVelocity[2] * ALTERNATE_CHASE_CAMERA_VELOCITY_FOLLOW_SCALE) *
                      ALTERNATE_CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE);
        if (reset) {
            state->view.eyePosition[0] = state->view.targetPosition[0] + heightOffset[0];
            state->view.eyePosition[1] = state->view.targetPosition[1] + heightOffset[1];
            state->view.eyePosition[2] = state->view.targetPosition[2] + heightOffset[2];
            state->eyeVelocity[0] = 0;
            state->eyeVelocity[1] = 0;
            state->eyeVelocity[2] = 0;
        }
        desiredTarget[0] = state->view.eyePosition[0] - state->view.targetPosition[0];
        desiredTarget[1] = state->view.eyePosition[1] - state->view.targetPosition[1];
        desiredTarget[2] = state->view.eyePosition[2] - state->view.targetPosition[2];
        lookDistance = __builtin_sqrtf(desiredTarget[0] * desiredTarget[0] +
                                       desiredTarget[1] * desiredTarget[1] +
                                       desiredTarget[2] * desiredTarget[2]);
        NormalizeVectorComponentsUnchecked(&desiredTarget[0], &desiredTarget[1], &desiredTarget[2]);
        if (lookDistance < ALTERNATE_CHASE_CAMERA_MINIMUM_DISTANCE) {
            state->view.eyePosition[0] = state->view.targetPosition[0] +
                                         desiredTarget[0] * ALTERNATE_CHASE_CAMERA_MINIMUM_DISTANCE;
            state->view.eyePosition[1] = state->view.targetPosition[1] +
                                         desiredTarget[1] * ALTERNATE_CHASE_CAMERA_MINIMUM_DISTANCE;
            state->view.eyePosition[2] = state->view.targetPosition[2] +
                                         desiredTarget[2] * ALTERNATE_CHASE_CAMERA_MINIMUM_DISTANCE;
        }
        if (g_nFinishDetectionDisabled &&
            g_nLoadedRaceTrackIndex != RACER_ALTERNATE_MOVEMENT_SCENE) {
            desiredTarget[0] = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
            desiredTarget[1] = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
            desiredTarget[2] = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
            state->view.targetPosition[0] = state->view.eyePosition[0] + desiredTarget[0];
            state->view.targetPosition[1] = state->view.eyePosition[1] + desiredTarget[1];
            state->view.targetPosition[2] = state->view.eyePosition[2] + desiredTarget[2];
        }
        desiredEye[0] = state->view.eyePosition[0];
        desiredEye[1] = state->view.eyePosition[1];
        desiredEye[2] = state->view.eyePosition[2];
        ResolveTrackPathProbeBranches(&state->pathTracking, desiredEye, desiredTarget);
        InterpolateTrackFogAtCamera(state);
        if (!reset) {
            desiredEye[0] = state->view.eyePosition[0];
            desiredEye[1] = state->view.eyePosition[1];
            desiredEye[2] = state->view.eyePosition[2];
            RunActiveTrackMovementProbe(
                oldEye, desiredEye, CAMERA_MOVEMENT_PROBE_RADIUS, &movementContact);
            desiredEye[0] = desiredEye[0] - state->view.eyePosition[0];
            desiredEye[1] = desiredEye[1] - state->view.eyePosition[1];
            desiredEye[2] = desiredEye[2] - state->view.eyePosition[2];
            state->eyeVelocity[0] += desiredEye[0];
            state->eyeVelocity[1] += desiredEye[1];
            state->eyeVelocity[2] += desiredEye[2];
            state->view.eyePosition[0] += desiredEye[0];
            state->view.eyePosition[1] += desiredEye[1];
            state->view.eyePosition[2] += desiredEye[2];
        }
        break;
    case CAMERA_FIRST_PERSON_MODE:
        desiredTarget[0] = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
        desiredTarget[1] = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
        desiredTarget[2] = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
        desiredEye[0] = racer->upVector[0];
        desiredEye[1] = racer->upVector[1];
        desiredEye[2] = racer->upVector[2];
        CrossProductWithXAxisFallback(desiredTarget, desiredEye, eyeDelta);
        desiredTarget[0] = state->view.targetPosition[0] - state->view.eyePosition[0];
        desiredTarget[1] = state->view.targetPosition[1] - state->view.eyePosition[1];
        desiredTarget[2] = state->view.targetPosition[2] - state->view.eyePosition[2];
        CrossProductWithXAxisFallback(eyeDelta, desiredTarget, desiredUp);
        NormalizeVectorComponentsUnchecked(&desiredUp[0], &desiredUp[1], &desiredUp[2]);
        state->view.upVector[0] =
            (f32)((f64)state->view.upVector[0] +
                  (f64)(desiredUp[0] - state->view.upVector[0]) * FIRST_PERSON_CAMERA_UP_RESPONSE);
        state->view.upVector[1] =
            (f32)((f64)state->view.upVector[1] +
                  (f64)(desiredUp[1] - state->view.upVector[1]) * FIRST_PERSON_CAMERA_UP_RESPONSE);
        state->view.upVector[2] =
            (f32)((f64)state->view.upVector[2] +
                  (f64)(desiredUp[2] - state->view.upVector[2]) * FIRST_PERSON_CAMERA_UP_RESPONSE);
        desiredTarget[0] = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
        desiredTarget[1] = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
        desiredTarget[2] = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
        desiredEye[0] =
            racer->chassisEndpoints[0][0] + desiredUp[0] * FIRST_PERSON_CAMERA_EYE_HEIGHT;
        desiredEye[1] =
            racer->chassisEndpoints[0][1] + desiredUp[1] * FIRST_PERSON_CAMERA_EYE_HEIGHT;
        desiredEye[2] =
            racer->chassisEndpoints[0][2] + desiredUp[2] * FIRST_PERSON_CAMERA_EYE_HEIGHT;
        desiredTarget[0] = racer->chassisEndpoints[0][0] + desiredTarget[0] +
                           desiredUp[0] * FIRST_PERSON_CAMERA_TARGET_HEIGHT;
        desiredTarget[1] = racer->chassisEndpoints[0][1] + desiredTarget[1] +
                           desiredUp[1] * FIRST_PERSON_CAMERA_TARGET_HEIGHT;
        desiredTarget[2] = racer->chassisEndpoints[0][2] + desiredTarget[2] +
                           desiredUp[2] * FIRST_PERSON_CAMERA_TARGET_HEIGHT;
        direction[0] = racer->rearTrackContact.surfaceCorrection[0] +
                       racer->frontTrackContact.surfaceCorrection[0];
        direction[1] = racer->rearTrackContact.surfaceCorrection[1] +
                       racer->frontTrackContact.surfaceCorrection[1];
        direction[2] = racer->rearTrackContact.surfaceCorrection[2] +
                       racer->frontTrackContact.surfaceCorrection[2];
        contactSpeed = __builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                                       direction[2] * direction[2]);
        eyeDelta[0] = desiredEye[0] - state->view.eyePosition[0];
        eyeDelta[1] = desiredEye[1] - state->view.eyePosition[1];
        eyeDelta[2] = desiredEye[2] - state->view.eyePosition[2];
        if (contactSpeed > 0) {
            NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
        } else {
            eyeDelta[0] = (f32)((f64)eyeDelta[0] -
                                (f64)eyeDelta[0] * FIRST_PERSON_CAMERA_STATIONARY_EYE_DAMPING);
            eyeDelta[1] = (f32)((f64)eyeDelta[1] -
                                (f64)eyeDelta[1] * FIRST_PERSON_CAMERA_STATIONARY_EYE_DAMPING);
            eyeDelta[2] = (f32)((f64)eyeDelta[2] -
                                (f64)eyeDelta[2] * FIRST_PERSON_CAMERA_STATIONARY_EYE_DAMPING);
        }
        lookDistance = DotProduct3(eyeDelta, direction);
        eyeDelta[0] = (f32)((f64)eyeDelta[0] - (f64)(direction[0] * lookDistance) *
                                                   FIRST_PERSON_CAMERA_EYE_CONTACT_DAMPING);
        eyeDelta[1] = (f32)((f64)eyeDelta[1] - (f64)(direction[1] * lookDistance) *
                                                   FIRST_PERSON_CAMERA_EYE_CONTACT_DAMPING);
        eyeDelta[2] = (f32)((f64)eyeDelta[2] - (f64)(direction[2] * lookDistance) *
                                                   FIRST_PERSON_CAMERA_EYE_CONTACT_DAMPING);
        state->view.eyePosition[0] += eyeDelta[0];
        state->view.eyePosition[1] += eyeDelta[1];
        state->view.eyePosition[2] += eyeDelta[2];
        eyeDelta[0] = desiredTarget[0] - state->view.targetPosition[0];
        eyeDelta[1] = desiredTarget[1] - state->view.targetPosition[1];
        eyeDelta[2] = desiredTarget[2] - state->view.targetPosition[2];
        if (contactSpeed == 0) {
            eyeDelta[0] = (f32)((f64)eyeDelta[0] -
                                (f64)eyeDelta[0] * FIRST_PERSON_CAMERA_STATIONARY_TARGET_DAMPING);
            eyeDelta[1] = (f32)((f64)eyeDelta[1] -
                                (f64)eyeDelta[1] * FIRST_PERSON_CAMERA_STATIONARY_TARGET_DAMPING);
            eyeDelta[2] = (f32)((f64)eyeDelta[2] -
                                (f64)eyeDelta[2] * FIRST_PERSON_CAMERA_STATIONARY_TARGET_DAMPING);
        }
        lookDistance = DotProduct3(eyeDelta, direction);
        eyeDelta[0] = (f32)((f64)eyeDelta[0] - (f64)(direction[0] * lookDistance) *
                                                   FIRST_PERSON_CAMERA_TARGET_CONTACT_DAMPING);
        eyeDelta[1] = (f32)((f64)eyeDelta[1] - (f64)(direction[1] * lookDistance) *
                                                   FIRST_PERSON_CAMERA_TARGET_CONTACT_DAMPING);
        eyeDelta[2] = (f32)((f64)eyeDelta[2] - (f64)(direction[2] * lookDistance) *
                                                   FIRST_PERSON_CAMERA_TARGET_CONTACT_DAMPING);
        state->view.targetPosition[0] += eyeDelta[0];
        state->view.targetPosition[1] += eyeDelta[1];
        state->view.targetPosition[2] += eyeDelta[2];
        if (reset) {
            state->view.eyePosition[0] = desiredEye[0];
            state->view.eyePosition[1] = desiredEye[1];
            state->view.eyePosition[2] = desiredEye[2];
            state->view.targetPosition[0] = desiredTarget[0];
            state->view.targetPosition[1] = desiredTarget[1];
            state->view.targetPosition[2] = desiredTarget[2];
        }
        ResolveTrackPathProbeBranches(&state->pathTracking, desiredEye, desiredTarget);
        InterpolateTrackFogAtCamera(state);
        break;
    case CAMERA_RECOVERY_PORTAL_MODE:
        oldEye[0] = state->view.eyePosition[0];
        oldEye[1] = state->view.eyePosition[1];
        oldEye[2] = state->view.eyePosition[2];
        probe = &state->pathTracking;
        CrossProductWithXAxisFallback(probe->sampleDirections[probe->activeSample],
                                      probe->sampleLateralDirections[probe->activeSample],
                                      eyeDelta);
        NormalizeVectorComponentsUnchecked(&eyeDelta[0], &eyeDelta[1], &eyeDelta[2]);
        desiredEye[0] = state->view.targetPosition[0] - state->view.eyePosition[0];
        desiredEye[1] = state->view.targetPosition[1] - state->view.eyePosition[1];
        desiredEye[2] = state->view.targetPosition[2] - state->view.eyePosition[2];
        lookDistance =
            __builtin_sqrtf(desiredEye[0] * desiredEye[0] + desiredEye[1] * desiredEye[1] +
                            desiredEye[2] * desiredEye[2]);
        desiredEye[0] = probe->samplePositions[probe->activeSample][0];
        desiredEye[1] = probe->samplePositions[probe->activeSample][1];
        desiredEye[2] = probe->samplePositions[probe->activeSample][2];
        targetX = desiredEye[0] + probe->sampleDirections[probe->activeSample][0] * lookDistance;
        targetY = desiredEye[1] + probe->sampleDirections[probe->activeSample][1] * lookDistance;
        targetZ = desiredEye[2] + probe->sampleDirections[probe->activeSample][2] * lookDistance;
        desiredTarget[0] = targetX;
        desiredTarget[1] = targetY;
        desiredTarget[2] = targetZ;
        upOffsetX = eyeDelta[0] * RECOVERY_CAMERA_HEIGHT;
        upOffsetY = eyeDelta[1] * RECOVERY_CAMERA_HEIGHT;
        upOffsetZ = eyeDelta[2] * RECOVERY_CAMERA_HEIGHT;
        desiredEye[0] -= state->view.eyePosition[0] + upOffsetX;
        desiredEye[1] -= state->view.eyePosition[1] + upOffsetY;
        desiredEye[2] -= state->view.eyePosition[2] + upOffsetZ;
        eyeStepX = desiredEye[0] * RECOVERY_CAMERA_RESPONSE;
        eyeStepY = desiredEye[1] * RECOVERY_CAMERA_RESPONSE;
        eyeStepZ = desiredEye[2] * RECOVERY_CAMERA_RESPONSE;
        lookDistance =
            __builtin_sqrtf(eyeStepX * eyeStepX + eyeStepY * eyeStepY + eyeStepZ * eyeStepZ);
        desiredTarget[0] = targetX - (state->view.targetPosition[0] + upOffsetX);
        desiredTarget[1] = targetY - (state->view.targetPosition[1] + upOffsetY);
        desiredTarget[2] = targetZ - (state->view.targetPosition[2] + upOffsetZ);
        targetX = desiredTarget[0] * RECOVERY_CAMERA_RESPONSE;
        targetY = desiredTarget[1] * RECOVERY_CAMERA_RESPONSE;
        targetZ = desiredTarget[2] * RECOVERY_CAMERA_RESPONSE;
        desiredEye[0] = eyeStepX;
        desiredEye[1] = eyeStepY;
        desiredEye[2] = eyeStepZ;
        desiredTarget[0] = targetX;
        desiredTarget[1] = targetY;
        desiredTarget[2] = targetZ;
        if (lookDistance < RECOVERY_CAMERA_EYE_STEP_LIMIT) {
            lookDistance = RECOVERY_CAMERA_EYE_MINIMUM_DIVISOR;
        } else {
            lookDistance *= RECOVERY_CAMERA_EYE_DIVISOR_SCALE;
        }
        desiredEye[0] /= lookDistance;
        desiredEye[1] /= lookDistance;
        desiredEye[2] /= lookDistance;
        lookDistance = __builtin_sqrtf(desiredTarget[0] * desiredTarget[0] +
                                       desiredTarget[1] * desiredTarget[1] +
                                       desiredTarget[2] * desiredTarget[2]);
        if (lookDistance < RECOVERY_CAMERA_TARGET_STEP_LIMIT) {
            lookDistance = RECOVERY_CAMERA_TARGET_MINIMUM_DIVISOR;
        } else {
            lookDistance *= RECOVERY_CAMERA_TARGET_DIVISOR_SCALE;
        }
        desiredTarget[0] /= lookDistance;
        desiredTarget[1] /= lookDistance;
        desiredTarget[2] /= lookDistance;
        state->view.eyePosition[0] += desiredEye[0];
        state->view.eyePosition[1] += desiredEye[1];
        state->view.eyePosition[2] += desiredEye[2];
        state->view.targetPosition[0] += desiredTarget[0];
        state->view.targetPosition[1] += desiredTarget[1];
        state->view.targetPosition[2] += desiredTarget[2];
        desiredEye[0] = state->view.eyePosition[0];
        desiredEye[1] = state->view.eyePosition[1];
        desiredEye[2] = state->view.eyePosition[2];
        RunActiveTrackMovementProbe(
            oldEye, desiredEye, CAMERA_MOVEMENT_PROBE_RADIUS, &movementContact);
        state->view.eyePosition[0] = desiredEye[0];
        state->view.eyePosition[1] = desiredEye[1];
        state->view.eyePosition[2] = desiredEye[2];
        break;
    }
    state->frameDisplacement[0] = previousEye[0] + state->view.eyePosition[0];
    state->frameDisplacement[1] = previousEye[1] + state->view.eyePosition[1];
    state->frameDisplacement[2] = previousEye[2] + state->view.eyePosition[2];
    direction[0] = state->view.targetPosition[0] - state->view.eyePosition[0];
    direction[1] = state->view.targetPosition[1] - state->view.eyePosition[1];
    direction[2] = state->view.targetPosition[2] - state->view.eyePosition[2];
    NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
    state->textureDepthOffset += DotProduct3(direction, state->frameDisplacement);
    if ((f64)state->speedFieldOfViewScale <
        (f64)racer->boostStrength - CAMERA_BOOST_FIELD_OF_VIEW_RAMP_STEP) {
        state->speedFieldOfViewScale =
            (f32)((f64)state->speedFieldOfViewScale + CAMERA_BOOST_FIELD_OF_VIEW_RAMP_STEP);
    } else {
        state->speedFieldOfViewScale = racer->boostStrength;
    }
}
