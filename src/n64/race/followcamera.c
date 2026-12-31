#include "n64/race/followcamera.h"

#include "common/memory.h"
#include "n64/track/trackfog.h"

#define TRANSFORM_CHASE_OFFSET(height, distance)                                                   \
    guMtxXFML((u32 *)&racer->cameraOrientation,                                                    \
              0,                                                                                   \
              heightScale *(height),                                                               \
              distanceScale *(distance),                                                           \
              &heightOffset[0],                                                                    \
              &heightOffset[1],                                                                    \
              &heightOffset[2])

#define CAMERA_LABEL_FADE_IN(value)                                                                \
    (CAMERA_LABEL_MAXIMUM_OPACITY - (value) < CAMERA_LABEL_OPACITY_STEP ?                          \
         CAMERA_LABEL_MAXIMUM_OPACITY :                                                            \
         (value) + CAMERA_LABEL_OPACITY_STEP)
#define CAMERA_LABEL_FADE_OUT(value)                                                               \
    ((value) < CAMERA_LABEL_OPACITY_STEP ? 0 : (value) - CAMERA_LABEL_OPACITY_STEP)

/*
 * @ghidraAddress USA: 0x800a2e38
 * Layouts, camera state identities, and compilation-unit details remain incomplete.
 */
void UpdateRacerFollowCamera(RaceViewportCameraCandidate *camera, s32 reset) {
    RacerPhysicsStateCandidate *racer = camera->racer;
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
    f32 lookDistance;
    f32 vectorLength;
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
    s32 cameraAttribute;
    s32 racerAttribute;
    s32 alternateCameraAttribute;
    s32 alternateRacerAttribute;

    for (i = 0; i < g_nCollisionRacerLimit; ++i) {
        if (camera->racerLabelNear[i] ||
            (camera->racerLabelInView[i] && camera->racerLabelVisibleTicks[i] > 0)) {
            ++camera->racerLabelVisibleTicks[i];
            camera->racerLabelHiddenTicks[i] = 0;
            if (g_nFinishDetectionDisabled) {
                camera->racerLabelOpacity[i] = CAMERA_LABEL_FADE_IN(camera->racerLabelOpacity[i]);
            } else if (camera->racerLabelVisibleTicks[i] < CAMERA_LABEL_VISIBLE_TICK_LIMIT) {
                camera->racerLabelOpacity[i] = CAMERA_LABEL_FADE_IN(camera->racerLabelOpacity[i]);
            } else {
                camera->racerLabelOpacity[i] = CAMERA_LABEL_FADE_OUT(camera->racerLabelOpacity[i]);
            }
        } else {
            if (camera->racerLabelHiddenTicks[i] < CAMERA_LABEL_HIDDEN_TICK_LIMIT) {
                ++camera->racerLabelHiddenTicks[i];
                if ((u32)(camera->racerLabelVisibleTicks[i] - 1) <
                    CAMERA_LABEL_VISIBLE_TICK_LIMIT - 1) {
                    --camera->racerLabelVisibleTicks[i];
                }
                camera->racerLabelOpacity[i] = CAMERA_LABEL_FADE_OUT(camera->racerLabelOpacity[i]);
            } else {
                ++camera->racerLabelHiddenTicks[i];
                camera->racerLabelVisibleTicks[i] = 0;
                camera->racerLabelOpacity[i] = 0;
            }
        }
    }
    racerIndex = racer->soundRacerIndex;
    if (racerIndex < g_nRaceLocalPlayerCount &&
        (g_adRacerControlInputs[racerIndex].button &
         g_adRacerInputMappings[racerIndex].racerLabelDisplayMask)) {
        for (i = 0; i < g_nCollisionRacerLimit; ++i) {
            camera->racerLabelVisibleTicks[i] = 1;
            camera->racerLabelHiddenTicks[i] = 0;
        }
    }
    if (racer->finishState) {
        camera->frameDisplacement[0] = 0;
        camera->frameDisplacement[1] = 0;
        camera->frameDisplacement[2] = 0;
        return;
    }
    previousEye[0] = -camera->view.eyePosition[0];
    previousEye[1] = -camera->view.eyePosition[1];
    previousEye[2] = -camera->view.eyePosition[2];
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
        oldEye[0] = camera->view.eyePosition[0];
        oldEye[1] = camera->view.eyePosition[1];
        oldEye[2] = camera->view.eyePosition[2];
        desiredTarget[0] = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
        desiredTarget[1] = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
        desiredTarget[2] = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
        desiredEye[0] = racer->upVector[0];
        desiredEye[1] = racer->upVector[1];
        desiredEye[2] = racer->upVector[2];
        CrossProductWithXAxisFallback(desiredTarget, desiredEye, eyeDelta);
        desiredTarget[0] = camera->view.targetPosition[0] - camera->view.eyePosition[0];
        desiredTarget[1] = camera->view.targetPosition[1] - camera->view.eyePosition[1];
        desiredTarget[2] = camera->view.targetPosition[2] - camera->view.eyePosition[2];
        CrossProductWithXAxisFallback(eyeDelta, desiredTarget, desiredUp);
        NormalizeVectorComponentsUnchecked(&desiredUp[0], &desiredUp[1], &desiredUp[2]);
        camera->view.upVector[0] =
            (f32)((f64)camera->view.upVector[0] +
                  (f64)(desiredUp[0] - racer->gravity.acceleration[0] * CHASE_CAMERA_GRAVITY_SCALE -
                        camera->view.upVector[0]) *
                      CHASE_CAMERA_UP_RESPONSE);
        camera->view.upVector[1] =
            (f32)((f64)camera->view.upVector[1] +
                  (f64)(desiredUp[1] - racer->gravity.acceleration[1] * CHASE_CAMERA_GRAVITY_SCALE -
                        camera->view.upVector[1]) *
                      CHASE_CAMERA_UP_RESPONSE);
        camera->view.upVector[2] =
            (f32)((f64)camera->view.upVector[2] +
                  (f64)(desiredUp[2] - racer->gravity.acceleration[2] * CHASE_CAMERA_GRAVITY_SCALE -
                        camera->view.upVector[2]) *
                      CHASE_CAMERA_UP_RESPONSE);
        eyeDelta[0] = camera->view.upVector[0];
        eyeDelta[1] = camera->view.upVector[1];
        eyeDelta[2] = camera->view.upVector[2];
        CrossProductWithXAxisFallback(desiredTarget, eyeDelta, direction);
        NormalizeVectorComponentsUnchecked(&eyeDelta[0], &eyeDelta[1], &eyeDelta[2]);
        NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
        lookDistance = DotProduct3(direction, desiredUp);
        camera->view.targetPosition[0] =
            (racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0]) *
                CHASE_CAMERA_TARGET_CHASSIS_FRACTION +
            racer->chassisEndpoints[1][0] + eyeDelta[0] * CHASE_CAMERA_TARGET_HEIGHT -
            direction[0] * lookDistance * CHASE_CAMERA_TARGET_ROLL_SCALE;
        camera->view.targetPosition[1] =
            (racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1]) *
                CHASE_CAMERA_TARGET_CHASSIS_FRACTION +
            racer->chassisEndpoints[1][1] + eyeDelta[1] * CHASE_CAMERA_TARGET_HEIGHT -
            direction[1] * lookDistance * CHASE_CAMERA_TARGET_ROLL_SCALE;
        camera->view.targetPosition[2] =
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
                                                camera->view.upVector[0],
                                                camera->view.upVector[1],
                                                camera->view.upVector[2]);
        switch (g_abCameraViewportKinds[g_nSplitScreenLayout][racer->soundRacerIndex]) {
        case CAMERA_VIEWPORT_FULL:
            TRANSFORM_CHASE_OFFSET(CHASE_CAMERA_FULL_HEIGHT, CHASE_CAMERA_FULL_DISTANCE);
            break;
        case CAMERA_VIEWPORT_HORIZONTAL_HALF:
            if (g_nFinishDetectionDisabled &&
                g_nLoadedRaceTrackIndex != RACER_ALTERNATE_MOVEMENT_SCENE) {
                TRANSFORM_CHASE_OFFSET(CHASE_CAMERA_HORIZONTAL_RACE_HEIGHT,
                                       CHASE_CAMERA_HORIZONTAL_RACE_DISTANCE);
            } else {
                TRANSFORM_CHASE_OFFSET(CHASE_CAMERA_HALF_MENU_HEIGHT,
                                       CHASE_CAMERA_HALF_MENU_DISTANCE);
            }
            break;
        case CAMERA_VIEWPORT_VERTICAL_HALF:
            if (g_nFinishDetectionDisabled &&
                g_nLoadedRaceTrackIndex != RACER_ALTERNATE_MOVEMENT_SCENE) {
                TRANSFORM_CHASE_OFFSET(CHASE_CAMERA_VERTICAL_RACE_HEIGHT,
                                       CHASE_CAMERA_VERTICAL_RACE_DISTANCE);
            } else {
                TRANSFORM_CHASE_OFFSET(CHASE_CAMERA_VERTICAL_MENU_HEIGHT,
                                       CHASE_CAMERA_VERTICAL_MENU_DISTANCE);
            }
            break;
        case CAMERA_VIEWPORT_QUARTER:
            if (g_nFinishDetectionDisabled &&
                g_nLoadedRaceTrackIndex != RACER_ALTERNATE_MOVEMENT_SCENE) {
                TRANSFORM_CHASE_OFFSET(CHASE_CAMERA_QUARTER_RACE_HEIGHT,
                                       CHASE_CAMERA_QUARTER_RACE_DISTANCE);
            } else {
                TRANSFORM_CHASE_OFFSET(CHASE_CAMERA_HALF_MENU_HEIGHT,
                                       CHASE_CAMERA_HALF_MENU_DISTANCE);
            }
            break;
        }
        displacement[0] = camera->view.eyePosition[0];
        displacement[1] = camera->view.eyePosition[1];
        displacement[2] = camera->view.eyePosition[2];
        desiredTarget[0] = camera->view.targetPosition[0] - camera->view.eyePosition[0];
        desiredTarget[1] = camera->view.targetPosition[1] - camera->view.eyePosition[1];
        desiredTarget[2] = camera->view.targetPosition[2] - camera->view.eyePosition[2];
        NormalizeVectorComponentsUnchecked(&desiredTarget[0], &desiredTarget[1], &desiredTarget[2]);
        desiredEye[0] =
            (camera->view.targetPosition[0] + heightOffset[0]) - camera->view.eyePosition[0];
        desiredEye[1] =
            (camera->view.targetPosition[1] + heightOffset[1]) - camera->view.eyePosition[1];
        desiredEye[2] =
            (camera->view.targetPosition[2] + heightOffset[2]) - camera->view.eyePosition[2];
        DotProduct3(desiredEye, desiredTarget);
        if (!g_nFinishDetectionDisabled ||
            g_nLoadedRaceTrackIndex == RACER_ALTERNATE_MOVEMENT_SCENE) {
            displacement[0] =
                (camera->view.targetPosition[0] + heightOffset[0]) - camera->view.eyePosition[0];
            displacement[1] =
                (camera->view.targetPosition[1] + heightOffset[1]) - camera->view.eyePosition[1];
            displacement[2] =
                (camera->view.targetPosition[2] + heightOffset[2]) - camera->view.eyePosition[2];
            memcpy(eyeDelta, displacement, sizeof(displacement));
            vectorLength = __builtin_sqrtf(displacement[0] * displacement[0] +
                                           displacement[1] * displacement[1] +
                                           displacement[2] * displacement[2]);
            eyeDelta[0] /= vectorLength;
            eyeDelta[1] /= vectorLength;
            eyeDelta[2] /= vectorLength;
            spring = CHASE_CAMERA_RACE_SPRING;
            camera->eyeVelocity[0] =
                (f32)((f64)camera->eyeVelocity[0] + (f64)displacement[0] * spring);
            camera->eyeVelocity[1] =
                (f32)((f64)camera->eyeVelocity[1] + (f64)displacement[1] * spring);
            camera->eyeVelocity[2] =
                (f32)((f64)camera->eyeVelocity[2] + (f64)displacement[2] * spring);
            camera->view.eyePosition[0] += camera->eyeVelocity[0];
            camera->view.eyePosition[1] += camera->eyeVelocity[1];
            camera->view.eyePosition[2] += camera->eyeVelocity[2];
            camera->eyeVelocity[0] =
                (f32)((f64)camera->eyeVelocity[0] * CHASE_CAMERA_VELOCITY_DAMPING);
            camera->eyeVelocity[1] =
                (f32)((f64)camera->eyeVelocity[1] * CHASE_CAMERA_VELOCITY_DAMPING);
            camera->eyeVelocity[2] =
                (f32)((f64)camera->eyeVelocity[2] * CHASE_CAMERA_VELOCITY_DAMPING);
            camera->eyeVelocity[0] =
                (f32)((f64)camera->eyeVelocity[0] +
                      ((f64)camera->racer->velocity[0] -
                       (f64)camera->eyeVelocity[0] * CHASE_CAMERA_VELOCITY_FOLLOW_SCALE) *
                          CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE);
            camera->eyeVelocity[1] =
                (f32)((f64)camera->eyeVelocity[1] +
                      ((f64)camera->racer->velocity[1] -
                       (f64)camera->eyeVelocity[1] * CHASE_CAMERA_VELOCITY_FOLLOW_SCALE) *
                          CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE);
            camera->eyeVelocity[2] =
                (f32)((f64)camera->eyeVelocity[2] +
                      ((f64)camera->racer->velocity[2] -
                       (f64)camera->eyeVelocity[2] * CHASE_CAMERA_VELOCITY_FOLLOW_SCALE) *
                          CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE);
        } else {
            displacement[0] =
                (camera->view.targetPosition[0] + heightOffset[0]) - camera->view.eyePosition[0];
            displacement[1] =
                (camera->view.targetPosition[1] + heightOffset[1]) - camera->view.eyePosition[1];
            displacement[2] =
                (camera->view.targetPosition[2] + heightOffset[2]) - camera->view.eyePosition[2];
            memcpy(eyeDelta, displacement, sizeof(displacement));
            vectorLength = __builtin_sqrtf(displacement[0] * displacement[0] +
                                           displacement[1] * displacement[1] +
                                           displacement[2] * displacement[2]);
            eyeDelta[0] /= vectorLength;
            eyeDelta[1] /= vectorLength;
            eyeDelta[2] /= vectorLength;
            spring = CHASE_CAMERA_MENU_SPRING;
            camera->eyeVelocity[0] =
                (f32)((f64)camera->eyeVelocity[0] + (f64)displacement[0] * spring);
            camera->eyeVelocity[1] =
                (f32)((f64)camera->eyeVelocity[1] + (f64)displacement[1] * spring);
            camera->eyeVelocity[2] =
                (f32)((f64)camera->eyeVelocity[2] + (f64)displacement[2] * spring);
            camera->view.eyePosition[0] += camera->eyeVelocity[0];
            camera->view.eyePosition[1] += camera->eyeVelocity[1];
            camera->view.eyePosition[2] += camera->eyeVelocity[2];
            camera->eyeVelocity[0] =
                (f32)((f64)camera->eyeVelocity[0] * CHASE_CAMERA_VELOCITY_DAMPING);
            camera->eyeVelocity[1] =
                (f32)((f64)camera->eyeVelocity[1] * CHASE_CAMERA_VELOCITY_DAMPING);
            camera->eyeVelocity[2] =
                (f32)((f64)camera->eyeVelocity[2] * CHASE_CAMERA_VELOCITY_DAMPING);
            camera->eyeVelocity[0] =
                (f32)((f64)camera->eyeVelocity[0] +
                      ((f64)camera->racer->velocity[0] -
                       (f64)camera->eyeVelocity[0] * CHASE_CAMERA_VELOCITY_FOLLOW_SCALE) *
                          CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE);
            camera->eyeVelocity[1] =
                (f32)((f64)camera->eyeVelocity[1] +
                      ((f64)camera->racer->velocity[1] -
                       (f64)camera->eyeVelocity[1] * CHASE_CAMERA_VELOCITY_FOLLOW_SCALE) *
                          CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE);
            camera->eyeVelocity[2] =
                (f32)((f64)camera->eyeVelocity[2] +
                      ((f64)camera->racer->velocity[2] -
                       (f64)camera->eyeVelocity[2] * CHASE_CAMERA_VELOCITY_FOLLOW_SCALE) *
                          CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE);
        }
        if (reset) {
            f32 eyeX = camera->view.targetPosition[0] + heightOffset[0];
            f32 eyeY = camera->view.targetPosition[1] + heightOffset[1];
            f32 eyeZ = camera->view.targetPosition[2] + heightOffset[2];

            camera->eyeVelocity[0] = 0;
            camera->eyeVelocity[1] = 0;
            camera->eyeVelocity[2] = 0;
            camera->view.eyePosition[0] = eyeX;
            camera->view.eyePosition[1] = eyeY;
            camera->view.eyePosition[2] = eyeZ;
        }
        desiredTarget[0] = camera->view.eyePosition[0] - camera->view.targetPosition[0];
        desiredTarget[1] = camera->view.eyePosition[1] - camera->view.targetPosition[1];
        desiredTarget[2] = camera->view.eyePosition[2] - camera->view.targetPosition[2];
        lookDistance = __builtin_sqrtf(desiredTarget[0] * desiredTarget[0] +
                                       desiredTarget[1] * desiredTarget[1] +
                                       desiredTarget[2] * desiredTarget[2]);
        NormalizeVectorComponentsUnchecked(&desiredTarget[0], &desiredTarget[1], &desiredTarget[2]);
        if (lookDistance < CHASE_CAMERA_MINIMUM_DISTANCE) {
            camera->view.eyePosition[0] =
                camera->view.targetPosition[0] + desiredTarget[0] * CHASE_CAMERA_MINIMUM_DISTANCE;
            camera->view.eyePosition[1] =
                camera->view.targetPosition[1] + desiredTarget[1] * CHASE_CAMERA_MINIMUM_DISTANCE;
            camera->view.eyePosition[2] =
                camera->view.targetPosition[2] + desiredTarget[2] * CHASE_CAMERA_MINIMUM_DISTANCE;
        }
        desiredEye[0] = camera->view.eyePosition[0];
        desiredEye[1] = camera->view.eyePosition[1];
        desiredEye[2] = camera->view.eyePosition[2];
        ResolveTrackPathProbeBranches(&camera->pathTracking, desiredEye, desiredTarget);
        cameraBranch = camera->pathTracking.activeSample;
        if ((s16)camera->pathTracking.branchAttributes[cameraBranch] !=
            (s16)racer->trackProbe.path.branchAttributes[racer->trackProbe.path.activeSample]) {
            racerAttribute =
                (s16)racer->trackProbe.path.branchAttributes[racer->trackProbe.path.activeSample];
            cameraAttribute = (s16)camera->pathTracking.branchAttributes[cameraBranch];
            alternateCameraAttribute = (s16)camera->pathTracking.branchAttributes[cameraBranch ^ 1];
            alternateRacerAttribute =
                (s16)racer->trackProbe.path
                    .branchAttributes[racer->trackProbe.path.activeSample ^ 1];
            if (camera->pathTracking.nodeIndices[cameraBranch ^ 1] == CAMERA_MISSING_PATH_NODE) {
                alternateCameraAttribute = CAMERA_MISSING_BRANCH_ATTRIBUTE;
            }
            if (racer->trackProbe.path.nodeIndices[racer->trackProbe.path.activeSample ^ 1] ==
                CAMERA_MISSING_PATH_NODE) {
                alternateRacerAttribute = RACER_MISSING_BRANCH_ATTRIBUTE;
            }
            if (cameraAttribute == alternateRacerAttribute ||
                alternateCameraAttribute == racerAttribute ||
                alternateCameraAttribute == alternateRacerAttribute) {
                branchChanged = 0;
            } else {
                f32 eyeX = camera->view.targetPosition[0] + heightOffset[0];
                f32 eyeY = camera->view.targetPosition[1] + heightOffset[1];
                f32 eyeZ = camera->view.targetPosition[2] + heightOffset[2];

                branchChanged = 1;
                camera->view.eyePosition[0] = eyeX;
                camera->view.eyePosition[1] = eyeY;
                camera->view.eyePosition[2] = eyeZ;
                camera->pathTracking = racer->trackProbe.path;
            }
        }
        InterpolateTrackFogAtCamera(camera);
        desiredEye[0] = racer->position[0] - camera->view.eyePosition[0];
        desiredEye[1] = racer->position[1] - camera->view.eyePosition[1];
        desiredEye[2] = racer->position[2] - camera->view.eyePosition[2];
        lookDistance =
            __builtin_sqrtf(desiredEye[0] * desiredEye[0] + desiredEye[1] * desiredEye[1] +
                            desiredEye[2] * desiredEye[2]);
        if (!reset && !branchChanged && lookDistance < CHASE_CAMERA_COLLISION_RANGE) {
            desiredEye[0] = camera->view.eyePosition[0];
            desiredEye[1] = camera->view.eyePosition[1];
            desiredEye[2] = camera->view.eyePosition[2];
            RunActiveTrackMovementProbe(
                oldEye, desiredEye, CAMERA_MOVEMENT_PROBE_RADIUS, &movementContact);
            desiredEye[0] = desiredEye[0] - camera->view.eyePosition[0];
            desiredEye[1] = desiredEye[1] - camera->view.eyePosition[1];
            desiredEye[2] = desiredEye[2] - camera->view.eyePosition[2];
            if (__builtin_sqrtf(desiredEye[0] * desiredEye[0] + desiredEye[1] * desiredEye[1] +
                                desiredEye[2] * desiredEye[2]) < CHASE_CAMERA_MAXIMUM_CORRECTION) {
                camera->eyeVelocity[0] += desiredEye[0];
                camera->eyeVelocity[1] += desiredEye[1];
                camera->eyeVelocity[2] += desiredEye[2];
                camera->view.eyePosition[0] += desiredEye[0];
                camera->view.eyePosition[1] += desiredEye[1];
                camera->view.eyePosition[2] += desiredEye[2];
            }
        }
        break;
    case CAMERA_ALTERNATE_CHASE_MODE:
        oldEye[0] = camera->view.eyePosition[0];
        oldEye[1] = camera->view.eyePosition[1];
        oldEye[2] = camera->view.eyePosition[2];
        desiredTarget[0] = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
        desiredTarget[1] = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
        desiredTarget[2] = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
        desiredEye[0] = racer->upVector[0];
        desiredEye[1] = racer->upVector[1];
        desiredEye[2] = racer->upVector[2];
        CrossProductWithXAxisFallback(desiredTarget, desiredEye, eyeDelta);
        desiredTarget[0] = camera->view.targetPosition[0] - camera->view.eyePosition[0];
        desiredTarget[1] = camera->view.targetPosition[1] - camera->view.eyePosition[1];
        desiredTarget[2] = camera->view.targetPosition[2] - camera->view.eyePosition[2];
        CrossProductWithXAxisFallback(eyeDelta, desiredTarget, desiredUp);
        NormalizeVectorComponentsUnchecked(&desiredUp[0], &desiredUp[1], &desiredUp[2]);
        camera->view.upVector[0] =
            (f32)((f64)camera->view.upVector[0] +
                  (f64)(desiredUp[0] -
                        racer->gravity.acceleration[0] * ALTERNATE_CHASE_CAMERA_GRAVITY_SCALE -
                        camera->view.upVector[0]) *
                      ALTERNATE_CHASE_CAMERA_UP_RESPONSE);
        camera->view.upVector[1] =
            (f32)((f64)camera->view.upVector[1] +
                  (f64)(desiredUp[1] -
                        racer->gravity.acceleration[1] * ALTERNATE_CHASE_CAMERA_GRAVITY_SCALE -
                        camera->view.upVector[1]) *
                      ALTERNATE_CHASE_CAMERA_UP_RESPONSE);
        camera->view.upVector[2] =
            (f32)((f64)camera->view.upVector[2] +
                  (f64)(desiredUp[2] -
                        racer->gravity.acceleration[2] * ALTERNATE_CHASE_CAMERA_GRAVITY_SCALE -
                        camera->view.upVector[2]) *
                      ALTERNATE_CHASE_CAMERA_UP_RESPONSE);
        eyeDelta[0] = camera->view.upVector[0];
        eyeDelta[1] = camera->view.upVector[1];
        eyeDelta[2] = camera->view.upVector[2];
        CrossProductWithXAxisFallback(desiredTarget, eyeDelta, direction);
        NormalizeVectorComponentsUnchecked(&eyeDelta[0], &eyeDelta[1], &eyeDelta[2]);
        NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
        lookDistance = DotProduct3(direction, desiredUp);
        camera->view.targetPosition[0] =
            (racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0]) *
                ALTERNATE_CHASE_CAMERA_TARGET_CHASSIS_FRACTION +
            racer->chassisEndpoints[1][0] + eyeDelta[0] * ALTERNATE_CHASE_CAMERA_TARGET_HEIGHT -
            direction[0] * lookDistance * ALTERNATE_CHASE_CAMERA_TARGET_ROLL_SCALE;
        camera->view.targetPosition[1] =
            (racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1]) *
                ALTERNATE_CHASE_CAMERA_TARGET_CHASSIS_FRACTION +
            racer->chassisEndpoints[1][1] + eyeDelta[1] * ALTERNATE_CHASE_CAMERA_TARGET_HEIGHT -
            direction[1] * lookDistance * ALTERNATE_CHASE_CAMERA_TARGET_ROLL_SCALE;
        camera->view.targetPosition[2] =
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
                                                camera->view.upVector[0],
                                                camera->view.upVector[1],
                                                camera->view.upVector[2]);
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
        displacement[0] = camera->view.eyePosition[0];
        displacement[1] = camera->view.eyePosition[1];
        displacement[2] = camera->view.eyePosition[2];
        desiredTarget[0] = camera->view.targetPosition[0] - camera->view.eyePosition[0];
        desiredTarget[1] = camera->view.targetPosition[1] - camera->view.eyePosition[1];
        desiredTarget[2] = camera->view.targetPosition[2] - camera->view.eyePosition[2];
        NormalizeVectorComponentsUnchecked(&desiredTarget[0], &desiredTarget[1], &desiredTarget[2]);
        desiredEye[0] =
            (camera->view.targetPosition[0] + heightOffset[0]) - camera->view.eyePosition[0];
        desiredEye[1] =
            (camera->view.targetPosition[1] + heightOffset[1]) - camera->view.eyePosition[1];
        desiredEye[2] =
            (camera->view.targetPosition[2] + heightOffset[2]) - camera->view.eyePosition[2];
        DotProduct3(desiredEye, desiredTarget);
        displacement[0] =
            (camera->view.targetPosition[0] + heightOffset[0]) - camera->view.eyePosition[0];
        displacement[1] =
            (camera->view.targetPosition[1] + heightOffset[1]) - camera->view.eyePosition[1];
        displacement[2] =
            (camera->view.targetPosition[2] + heightOffset[2]) - camera->view.eyePosition[2];
        memcpy(eyeDelta, displacement, sizeof(displacement));
        vectorLength =
            __builtin_sqrtf(displacement[0] * displacement[0] + displacement[1] * displacement[1] +
                            displacement[2] * displacement[2]);
        eyeDelta[0] /= vectorLength;
        eyeDelta[1] /= vectorLength;
        eyeDelta[2] /= vectorLength;
        spring = ALTERNATE_CHASE_CAMERA_SPRING;
        camera->eyeVelocity[0] = (f32)((f64)camera->eyeVelocity[0] + (f64)displacement[0] * spring);
        camera->eyeVelocity[1] = (f32)((f64)camera->eyeVelocity[1] + (f64)displacement[1] * spring);
        camera->eyeVelocity[2] = (f32)((f64)camera->eyeVelocity[2] + (f64)displacement[2] * spring);
        camera->view.eyePosition[0] += camera->eyeVelocity[0];
        camera->view.eyePosition[1] += camera->eyeVelocity[1];
        camera->view.eyePosition[2] += camera->eyeVelocity[2];
        camera->eyeVelocity[0] =
            (f32)((f64)camera->eyeVelocity[0] * ALTERNATE_CHASE_CAMERA_VELOCITY_DAMPING);
        camera->eyeVelocity[1] =
            (f32)((f64)camera->eyeVelocity[1] * ALTERNATE_CHASE_CAMERA_VELOCITY_DAMPING);
        camera->eyeVelocity[2] =
            (f32)((f64)camera->eyeVelocity[2] * ALTERNATE_CHASE_CAMERA_VELOCITY_DAMPING);
        camera->eyeVelocity[0] =
            (f32)((f64)camera->eyeVelocity[0] +
                  ((f64)camera->racer->velocity[0] -
                   (f64)camera->eyeVelocity[0] * ALTERNATE_CHASE_CAMERA_VELOCITY_FOLLOW_SCALE) *
                      ALTERNATE_CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE);
        camera->eyeVelocity[1] =
            (f32)((f64)camera->eyeVelocity[1] +
                  ((f64)camera->racer->velocity[1] -
                   (f64)camera->eyeVelocity[1] * ALTERNATE_CHASE_CAMERA_VELOCITY_FOLLOW_SCALE) *
                      ALTERNATE_CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE);
        camera->eyeVelocity[2] =
            (f32)((f64)camera->eyeVelocity[2] +
                  ((f64)camera->racer->velocity[2] -
                   (f64)camera->eyeVelocity[2] * ALTERNATE_CHASE_CAMERA_VELOCITY_FOLLOW_SCALE) *
                      ALTERNATE_CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE);
        if (reset) {
            f32 eyeX = camera->view.targetPosition[0] + heightOffset[0];
            f32 eyeY = camera->view.targetPosition[1] + heightOffset[1];
            f32 eyeZ = camera->view.targetPosition[2] + heightOffset[2];

            camera->eyeVelocity[0] = 0;
            camera->eyeVelocity[1] = 0;
            camera->eyeVelocity[2] = 0;
            camera->view.eyePosition[0] = eyeX;
            camera->view.eyePosition[1] = eyeY;
            camera->view.eyePosition[2] = eyeZ;
        }
        desiredTarget[0] = camera->view.eyePosition[0] - camera->view.targetPosition[0];
        desiredTarget[1] = camera->view.eyePosition[1] - camera->view.targetPosition[1];
        desiredTarget[2] = camera->view.eyePosition[2] - camera->view.targetPosition[2];
        lookDistance = __builtin_sqrtf(desiredTarget[0] * desiredTarget[0] +
                                       desiredTarget[1] * desiredTarget[1] +
                                       desiredTarget[2] * desiredTarget[2]);
        NormalizeVectorComponentsUnchecked(&desiredTarget[0], &desiredTarget[1], &desiredTarget[2]);
        if (lookDistance < ALTERNATE_CHASE_CAMERA_MINIMUM_DISTANCE) {
            camera->view.eyePosition[0] =
                camera->view.targetPosition[0] +
                desiredTarget[0] * ALTERNATE_CHASE_CAMERA_MINIMUM_DISTANCE;
            camera->view.eyePosition[1] =
                camera->view.targetPosition[1] +
                desiredTarget[1] * ALTERNATE_CHASE_CAMERA_MINIMUM_DISTANCE;
            camera->view.eyePosition[2] =
                camera->view.targetPosition[2] +
                desiredTarget[2] * ALTERNATE_CHASE_CAMERA_MINIMUM_DISTANCE;
        }
        if (g_nFinishDetectionDisabled &&
            g_nLoadedRaceTrackIndex != RACER_ALTERNATE_MOVEMENT_SCENE) {
            direction[0] = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
            direction[1] = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
            direction[2] = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
            camera->view.targetPosition[0] = camera->view.eyePosition[0] + direction[0];
            camera->view.targetPosition[1] = camera->view.eyePosition[1] + direction[1];
            camera->view.targetPosition[2] = camera->view.eyePosition[2] + direction[2];
        }
        desiredEye[0] = camera->view.eyePosition[0];
        desiredEye[1] = camera->view.eyePosition[1];
        desiredEye[2] = camera->view.eyePosition[2];
        ResolveTrackPathProbeBranches(&camera->pathTracking, desiredEye, desiredTarget);
        InterpolateTrackFogAtCamera(camera);
        if (!reset) {
            desiredEye[0] = camera->view.eyePosition[0];
            desiredEye[1] = camera->view.eyePosition[1];
            desiredEye[2] = camera->view.eyePosition[2];
            RunActiveTrackMovementProbe(
                oldEye, desiredEye, CAMERA_MOVEMENT_PROBE_RADIUS, &movementContact);
            desiredEye[0] = desiredEye[0] - camera->view.eyePosition[0];
            desiredEye[1] = desiredEye[1] - camera->view.eyePosition[1];
            desiredEye[2] = desiredEye[2] - camera->view.eyePosition[2];
            camera->eyeVelocity[0] += desiredEye[0];
            camera->eyeVelocity[1] += desiredEye[1];
            camera->eyeVelocity[2] += desiredEye[2];
            camera->view.eyePosition[0] += desiredEye[0];
            camera->view.eyePosition[1] += desiredEye[1];
            camera->view.eyePosition[2] += desiredEye[2];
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
        desiredTarget[0] = camera->view.targetPosition[0] - camera->view.eyePosition[0];
        desiredTarget[1] = camera->view.targetPosition[1] - camera->view.eyePosition[1];
        desiredTarget[2] = camera->view.targetPosition[2] - camera->view.eyePosition[2];
        CrossProductWithXAxisFallback(eyeDelta, desiredTarget, desiredUp);
        NormalizeVectorComponentsUnchecked(&desiredUp[0], &desiredUp[1], &desiredUp[2]);
        camera->view.upVector[0] =
            (f32)((f64)camera->view.upVector[0] +
                  (f64)(desiredUp[0] - camera->view.upVector[0]) * FIRST_PERSON_CAMERA_UP_RESPONSE);
        camera->view.upVector[1] =
            (f32)((f64)camera->view.upVector[1] +
                  (f64)(desiredUp[1] - camera->view.upVector[1]) * FIRST_PERSON_CAMERA_UP_RESPONSE);
        camera->view.upVector[2] =
            (f32)((f64)camera->view.upVector[2] +
                  (f64)(desiredUp[2] - camera->view.upVector[2]) * FIRST_PERSON_CAMERA_UP_RESPONSE);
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
        vectorLength = __builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                                       direction[2] * direction[2]);
        eyeDelta[0] = desiredEye[0] - camera->view.eyePosition[0];
        eyeDelta[1] = desiredEye[1] - camera->view.eyePosition[1];
        eyeDelta[2] = desiredEye[2] - camera->view.eyePosition[2];
        if (vectorLength > 0) {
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
        camera->view.eyePosition[0] += eyeDelta[0];
        camera->view.eyePosition[1] += eyeDelta[1];
        camera->view.eyePosition[2] += eyeDelta[2];
        eyeDelta[0] = desiredTarget[0] - camera->view.targetPosition[0];
        eyeDelta[1] = desiredTarget[1] - camera->view.targetPosition[1];
        eyeDelta[2] = desiredTarget[2] - camera->view.targetPosition[2];
        if (vectorLength == 0) {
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
        camera->view.targetPosition[0] += eyeDelta[0];
        camera->view.targetPosition[1] += eyeDelta[1];
        camera->view.targetPosition[2] += eyeDelta[2];
        if (reset) {
            camera->view.eyePosition[0] = desiredEye[0];
            camera->view.eyePosition[1] = desiredEye[1];
            camera->view.eyePosition[2] = desiredEye[2];
            camera->view.targetPosition[0] = desiredTarget[0];
            camera->view.targetPosition[1] = desiredTarget[1];
            camera->view.targetPosition[2] = desiredTarget[2];
        }
        ResolveTrackPathProbeBranches(&camera->pathTracking, desiredEye, desiredTarget);
        InterpolateTrackFogAtCamera(camera);
        break;
    case CAMERA_RECOVERY_PORTAL_MODE:
        oldEye[0] = camera->view.eyePosition[0];
        oldEye[1] = camera->view.eyePosition[1];
        oldEye[2] = camera->view.eyePosition[2];
        i = camera->pathTracking.activeSample;
        CrossProductWithXAxisFallback(camera->pathTracking.sampleDirections[i],
                                      camera->pathTracking.sampleLateralDirections[i],
                                      eyeDelta);
        NormalizeVectorComponentsUnchecked(&eyeDelta[0], &eyeDelta[1], &eyeDelta[2]);
        desiredEye[0] = camera->view.targetPosition[0] - camera->view.eyePosition[0];
        desiredEye[1] = camera->view.targetPosition[1] - camera->view.eyePosition[1];
        desiredEye[2] = camera->view.targetPosition[2] - camera->view.eyePosition[2];
        lookDistance =
            __builtin_sqrtf(desiredEye[0] * desiredEye[0] + desiredEye[1] * desiredEye[1] +
                            desiredEye[2] * desiredEye[2]);
        memcpy(desiredEye, camera->pathTracking.samplePositions[i], sizeof(desiredEye));
        memcpy(desiredTarget, camera->pathTracking.samplePositions[i], sizeof(desiredTarget));
        desiredTarget[0] += camera->pathTracking.sampleDirections[i][0] * lookDistance;
        desiredTarget[1] += camera->pathTracking.sampleDirections[i][1] * lookDistance;
        desiredTarget[2] += camera->pathTracking.sampleDirections[i][2] * lookDistance;
        upOffsetX = eyeDelta[0] * RECOVERY_CAMERA_HEIGHT;
        upOffsetY = eyeDelta[1] * RECOVERY_CAMERA_HEIGHT;
        upOffsetZ = eyeDelta[2] * RECOVERY_CAMERA_HEIGHT;
        desiredEye[0] -= camera->view.eyePosition[0] + upOffsetX;
        desiredEye[1] -= camera->view.eyePosition[1] + upOffsetY;
        desiredEye[2] -= camera->view.eyePosition[2] + upOffsetZ;
        eyeStepX = desiredEye[0] * RECOVERY_CAMERA_RESPONSE;
        eyeStepY = desiredEye[1] * RECOVERY_CAMERA_RESPONSE;
        eyeStepZ = desiredEye[2] * RECOVERY_CAMERA_RESPONSE;
        lookDistance =
            __builtin_sqrtf(eyeStepX * eyeStepX + eyeStepY * eyeStepY + eyeStepZ * eyeStepZ);
        desiredTarget[0] = desiredTarget[0] - (camera->view.targetPosition[0] + upOffsetX);
        desiredTarget[1] = desiredTarget[1] - (camera->view.targetPosition[1] + upOffsetY);
        desiredTarget[2] = desiredTarget[2] - (camera->view.targetPosition[2] + upOffsetZ);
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
        camera->view.eyePosition[0] += desiredEye[0];
        camera->view.eyePosition[1] += desiredEye[1];
        camera->view.eyePosition[2] += desiredEye[2];
        camera->view.targetPosition[0] += desiredTarget[0];
        camera->view.targetPosition[1] += desiredTarget[1];
        camera->view.targetPosition[2] += desiredTarget[2];
        desiredEye[0] = camera->view.eyePosition[0];
        desiredEye[1] = camera->view.eyePosition[1];
        desiredEye[2] = camera->view.eyePosition[2];
        RunActiveTrackMovementProbe(
            oldEye, desiredEye, CAMERA_MOVEMENT_PROBE_RADIUS, &movementContact);
        camera->view.eyePosition[0] = desiredEye[0];
        camera->view.eyePosition[1] = desiredEye[1];
        camera->view.eyePosition[2] = desiredEye[2];
        break;
    }
    camera->frameDisplacement[0] = previousEye[0] + camera->view.eyePosition[0];
    camera->frameDisplacement[1] = previousEye[1] + camera->view.eyePosition[1];
    camera->frameDisplacement[2] = previousEye[2] + camera->view.eyePosition[2];
    eyeDelta[0] = camera->view.targetPosition[0] - camera->view.eyePosition[0];
    eyeDelta[1] = camera->view.targetPosition[1] - camera->view.eyePosition[1];
    eyeDelta[2] = camera->view.targetPosition[2] - camera->view.eyePosition[2];
    NormalizeVectorComponentsUnchecked(&eyeDelta[0], &eyeDelta[1], &eyeDelta[2]);
    camera->textureDepthOffset += DotProduct3(eyeDelta, camera->frameDisplacement);
    if ((f64)camera->speedFieldOfViewScale <
        (f64)racer->boostStrength - CAMERA_BOOST_FIELD_OF_VIEW_RAMP_STEP) {
        camera->speedFieldOfViewScale =
            (f32)((f64)camera->speedFieldOfViewScale + CAMERA_BOOST_FIELD_OF_VIEW_RAMP_STEP);
    } else {
        camera->speedFieldOfViewScale = racer->boostStrength;
    }
}
