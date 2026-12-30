#include "weaponupdate.h"

#include "n64/drafts/weaponrender.h"
#include "n64/drafts/weaponrender_types.h"
#include "n64/lighting.h"
#include "n64/racerreset.h"
#include "n64/rotatingbeamcreate.h"
#include "n64/sceneallocation.h"
#include "n64/visiblescene.h"
#include "portal.h"

RacerWeaponControllerCandidate *CreateRacerWeaponController(RacerPhysicsStateCandidate *racer) {
    RacerWeaponControllerCandidate *controller;
    s32 mount;

    controller = AllocateSceneObject(sizeof(*controller));
    if (!controller) {
        return 0;
    }
    InitializePairedLightSets(&controller->lighting);
    controller->renderable.scene.update = (SceneObjectUpdate *)UpdateRacerWeaponController;
    controller->renderable.scene.render = (SceneObjectRender *)RenderRacerWeaponController;
    controller->renderable.position[0] = 0.0f;
    controller->renderable.position[1] = 0.0f;
    controller->renderable.position[2] = 0.0f;
    controller->deploymentOffset[0] = 0.0f;
    controller->deploymentOffset[1] = 0.0f;
    controller->deploymentOffset[2] = 0.0f;
    controller->upVector[0] = 0.0f;
    controller->upVector[2] = 0.0f;
    controller->addedOffset[0] = 0.0f;
    controller->addedOffset[1] = 0.0f;
    controller->addedOffset[2] = 0.0f;
    controller->phase = 0;
    controller->transitionWeight = 0;
    controller->racer = racer;
    controller->baseHingeAngle = 0.0f;
    controller->tipHingeAngle = 0.0f;
    controller->updateHingeMatrices = 1;
    controller->attachmentVerticalOffset = 0.0f;
    controller->activeMountMask = 0;
    controller->mountConfiguration = 0;
    controller->renderable.flags |= VISIBLE_SCENE_DEFERRED;
    controller->upVector[1] = 1.0f;
    for (mount = 0; mount < RACER_WEAPON_MOUNT_COUNT; mount++) {
        racer->weaponMountPositions[mount][0] = 0.0f;
        racer->weaponMountPositions[mount][1] = 0.0f;
        racer->weaponMountPositions[mount][2] = 0.0f;
    }
    return controller;
}

/*
 * @ghidraAddress USA: 0x800c6978
 * @stub
 * Weapon identifiers and effect layouts remain unfinished.
 */
void UpdateRacerWeaponController(WeaponUpdateControllerCandidate *controller,
                                 SceneObject *previous) {
    WeaponUpdateRacerCandidate *racer = controller->racer;
    f32 impact[3];
    f32 direction[3];
    f32 origin[3];
    f32 endpoint[3];
    f32 separation[3];
    s32 articulatedMasks[4] = {0, 1, 5, 21};
    s32 singleHingeMasks[5] = {0, 4, 12, 14, 30};
    s32 opposingMasks[6] = {0, 16, 20, 28, 30, 31};
    f32 targetX;
    f32 targetY;
    f32 targetZ;
    f32 scalar;
    f32 projectedDistance;
    f32 distance;
    s32 hit;
    s32 anyActive;
    s32 hingeLimit;
    f32 addedUp;
    f32 addedForward;
    s32 complete;
    s32 i;

    memcpy(controller->renderable.position, racer->chassisEndpoints[1], sizeof(f32) * 3);
    if (racer->weaponActivityFrames) {
        --racer->weaponActivityFrames;
    }
    switch (controller->phase) {
    case WEAPON_UPDATE_IDLE:
        if (racer->nPendingWeapon == -1) {
            break;
        }
        controller->weaponType = racer->nPendingWeapon;
        controller->phase = WEAPON_UPDATE_DEPLOYING;
        controller->deploymentOffset[0] =
            racer->upVector[0] * WEAPON_DEPLOY_UP_OFFSET -
            racer->weaponAimDirection[0] * WEAPON_DEPLOY_FORWARD_OFFSET;
        controller->deploymentOffset[1] =
            racer->upVector[1] * WEAPON_DEPLOY_UP_OFFSET -
            racer->weaponAimDirection[1] * WEAPON_DEPLOY_FORWARD_OFFSET;
        controller->deploymentOffset[2] =
            racer->upVector[2] * WEAPON_DEPLOY_UP_OFFSET -
            racer->weaponAimDirection[2] * WEAPON_DEPLOY_FORWARD_OFFSET;
        controller->transitionWeight = 0;
        controller->motionOscillation = 0;
        controller->motionOscillationAngle = 0;
        controller->attachmentVerticalOffset = 0;
        controller->updateHingeMatrices = 1;
        controller->mountConfiguration =
            g_apWeaponMountConfigurationsByType[controller->weaponType];
        controller->activeMountMask = controller->mountConfiguration->activeMountMask;
        memcpy(controller->renderable.position, racer->chassisEndpoints[0], sizeof(f32) * 3);
        controller->unrecoveredAttachmentWeight = WEAPON_DEPLOY_INITIAL_UP_WEIGHT;
        racer->nPendingWeapon = -1;
        switch (controller->weaponType) {
        case 22:
        case 23:
        case 24:
        case 25:
            controller->baseHingeAngle = LAUNCHER_INITIAL_YAW;
            controller->tipHingeAngle = LAUNCHER_INITIAL_TIP;
            controller->secondaryTipHingeAngle = LAUNCHER_INITIAL_YAW;
            controller->attachmentVerticalOffset = LAUNCHER_INITIAL_HEIGHT;
            for (i = 0; i < WEAPON_UPDATE_MOUNT_SLOT_COUNT; ++i) {
                if ((controller->activeMountMask >> i) & 1) {
                    controller->effect.launcher.slotStates[i] = WEAPON_LAUNCHER_SLOT_QUEUED;
                } else {
                    controller->effect.launcher.slotStates[i] = WEAPON_UPDATE_MOUNT_SLOT_INACTIVE;
                }
            }
            controller->effect.launcher.slotStates[0] = 2;
            controller->effect.launcher.slotStates[1] = 1;
            controller->effect.launcher.coverOffsets[0] = 0;
            controller->effect.launcher.coverOffsets[1] = 0;
            controller->effect.launcher.retractionOffsets[0] = LAUNCHER_INITIAL_RETRACTION_OFFSET;
            controller->effect.launcher.retractionOffsets[1] = LAUNCHER_INITIAL_RETRACTION_OFFSET;
            break;
        case 9:
        case 14:
        case 19:
            controller->baseHingeAngle = ARTICULATED_INITIAL_YAW;
            controller->tipHingeAngle = ARTICULATED_INITIAL_TIP;
            break;
        case 10:
        case 15:
        case 20:
            controller->baseHingeAngle = SINGLE_HINGE_INITIAL_YAW;
            controller->tipHingeAngle = 0;
            break;
        case 11:
        case 16:
        case 21:
            controller->baseHingeAngle = OPPOSING_INITIAL_YAW;
            controller->tipHingeAngle = OPPOSING_INITIAL_TIP;
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 12:
        case 13:
        case 17:
        case 18:
            controller->baseHingeAngle = FIXED_HINGE_INITIAL_ANGLE;
            controller->tipHingeAngle = FIXED_HINGE_INITIAL_ANGLE;
            break;
        case 4:
            controller->effect.launcher.coverOffsets[0] = 0;
            controller->effect.launcher.coverOffsets[1] = 0;
            controller->attachmentVerticalOffset = RISING_MOUNT_INITIAL_HEIGHT;
            /* Fall through. */
        case 0:
        case 30:
            controller->baseHingeAngle = 0;
            controller->tipHingeAngle = RISING_MOUNT_INITIAL_TIP;
            break;
        case 1:
            controller->baseHingeAngle = 0;
            controller->tipHingeAngle = AIMED_INITIAL_TIP;
            controller->secondaryTipHingeAngle = AIMED_INITIAL_SECONDARY_TIP;
            controller->attachmentVerticalOffset = AIMED_INITIAL_HEIGHT;
            break;
        case 2:
        case 26:
        case 27:
        case 29:
        case 31:
            controller->baseHingeAngle = 0;
            controller->tipHingeAngle = 0;
            controller->secondaryTipHingeAngle = 0;
            controller->attachmentVerticalOffset = 0;
            break;
        case 28:
            controller->baseHingeAngle = 0;
            controller->tipHingeAngle = 0;
            controller->secondaryTipHingeAngle = 0;
            controller->attachmentVerticalOffset = 0;
            controller->effect.aimed.direction[0] = racer->weaponAimDirection[0];
            controller->effect.aimed.direction[1] = racer->weaponAimDirection[1];
            controller->effect.aimed.direction[2] = racer->weaponAimDirection[2];
            break;
        case 33:
            controller->baseHingeAngle = 0;
            controller->tipHingeAngle = 2.0f;
            controller->secondaryTipHingeAngle = 0;
            break;
        case 3:
            controller->effect.rotatingBeam.elapsedFrames = 0;
            controller->tipHingeAngle = 0;
            controller->secondaryTipHingeAngle = 0;
            controller->baseHingeAngle = RETRACTING_INITIAL_YAW;
            controller->attachmentVerticalOffset = RETRACTING_INITIAL_HEIGHT;
            break;
        }
        break;
    case WEAPON_UPDATE_DEPLOYING:
        controller->unrecoveredAttachmentWeight =
            (f32)((f64)controller->unrecoveredAttachmentWeight + WEAPON_DEPLOY_UP_WEIGHT_STEP);
        if ((f64)controller->unrecoveredAttachmentWeight > WEAPON_DEPLOY_UP_WEIGHT_MAXIMUM_TEST) {
            controller->unrecoveredAttachmentWeight = WEAPON_DEPLOY_UP_WEIGHT_MAXIMUM;
        }
        memcpy(controller->renderable.position, racer->chassisEndpoints[1], sizeof(f32) * 3);
        controller->transitionWeight += WEAPON_UPDATE_DEPLOY_WEIGHT_STEP;
        if (controller->transitionWeight > WEAPON_UPDATE_DEPLOY_WEIGHT_MAXIMUM) {
            controller->transitionWeight = 0;
            switch (controller->weaponType) {
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25:
            case 27:
            case 28:
                controller->phase = WEAPON_UPDATE_RETRACTING;
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 26:
            case 29:
            case 30:
            case 31:
            case 33:
                racer->nWeaponCode = controller->weaponType;
                racer->remainingWeaponShots =
                    g_adWeaponActivationConfigurations[controller->weaponType].shotCount;
                racer->unrecoveredWeaponParameter =
                    (f32)g_adWeaponActivationConfigurations[controller->weaponType]
                        .unrecoveredWeaponParameter;
                controller->phase = WEAPON_UPDATE_READY;
                break;
            }
        }
        switch (controller->weaponType) {
        case 1:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + AIMED_DEPLOY_YAW_STEP);
            break;
        case 31:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + ROTATING_DEPLOY_YAW_STEP);
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + ROTATING_DEPLOY_TIP_STEP);
            controller->secondaryTipHingeAngle =
                (f32)((f64)controller->secondaryTipHingeAngle + ROTATING_DEPLOY_SECONDARY_STEP);
            break;
        case 26:
        case 27:
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + OPPOSING_DEPLOY_TIP_STEP);
            if ((f64)controller->tipHingeAngle >= OPPOSING_DEPLOY_TIP_LIMIT) {
                controller->tipHingeAngle = 0;
                controller->secondaryTipHingeAngle += OPPOSING_DEPLOY_SECONDARY_STEP;
                if (controller->secondaryTipHingeAngle > OPPOSING_DEPLOY_SECONDARY_LIMIT) {
                    controller->secondaryTipHingeAngle = 0;
                }
            }
            break;
        case 3:
            controller->secondaryTipHingeAngle =
                (f32)((f64)controller->secondaryTipHingeAngle + RETRACTING_DEPLOY_SECONDARY_STEP);
            break;
        case 29:
            if (controller->phase != WEAPON_UPDATE_READY) {
                controller->baseHingeAngle =
                    InterpolateFloatWith4096Weight(RISING_DEPLOY_ANGLE_START,
                                                   RISING_DEPLOY_YAW_TARGET,
                                                   (f32)(controller->transitionWeight >> 3));
                controller->tipHingeAngle =
                    InterpolateFloatWith4096Weight(RISING_DEPLOY_ANGLE_START,
                                                   RISING_DEPLOY_TIP_TARGET,
                                                   (f32)(controller->transitionWeight >> 3));
            }
            break;
        case 4:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + SPINNING_MOUNT_DEPLOY_YAW_STEP);
            if (controller->baseHingeAngle >= SPINNING_MOUNT_YAW_PERIOD) {
                controller->baseHingeAngle -= SPINNING_MOUNT_YAW_PERIOD;
            }
            break;
        case 33:
            controller->baseHingeAngle += controller->tipHingeAngle;
            break;
        case 2:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + SIMPLE_MOUNT_YAW_STEP);
            break;
        case 28:
            controller->effect.aimed.direction[0] = racer->weaponAimDirection[0];
            controller->effect.aimed.direction[1] = racer->weaponAimDirection[1];
            controller->effect.aimed.direction[2] = racer->weaponAimDirection[2];
            break;
        }
        break;
    case WEAPON_UPDATE_RETRACTING:
        memcpy(controller->renderable.position, racer->chassisEndpoints[1], sizeof(f32) * 3);
        controller->unrecoveredAttachmentWeight =
            (f32)((f64)controller->unrecoveredAttachmentWeight - WEAPON_RETRACT_UP_WEIGHT_STEP);
        if ((f64)controller->unrecoveredAttachmentWeight < WEAPON_RETRACT_UP_WEIGHT_MINIMUM_TEST) {
            controller->unrecoveredAttachmentWeight = WEAPON_RETRACT_UP_WEIGHT_MINIMUM;
        }
        complete = 0;
        switch (controller->mountConfiguration->animationType) {
        case 0:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + SERIAL_HINGE_RETRACTION_STEP);
            if ((f64)controller->baseHingeAngle > SERIAL_HINGE_RETRACTION_LIMIT_DOUBLE) {
                controller->baseHingeAngle = SERIAL_HINGE_RETRACTION_LIMIT;
                controller->tipHingeAngle =
                    (f32)((f64)controller->tipHingeAngle + SERIAL_TIP_RETRACTION_STEP);
                if ((f64)controller->tipHingeAngle > SERIAL_HINGE_RETRACTION_LIMIT_DOUBLE) {
                    complete = 1;
                }
            }
            break;
        case 1:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + RISING_RETRACTION_YAW_STEP);
            controller->tipHingeAngle = InterpolateFloatWith4096Weight(
                controller->tipHingeAngle, RISING_RETRACTION_TIP_TARGET, RISING_RETRACTION_WEIGHT);
            controller->attachmentVerticalOffset =
                InterpolateFloatWith4096Weight(controller->attachmentVerticalOffset,
                                               RISING_RETRACTION_HEIGHT_TARGET,
                                               RISING_RETRACTION_WEIGHT);
            if ((f64)controller->tipHingeAngle >= 0) {
                controller->tipHingeAngle = 0;
                controller->attachmentVerticalOffset = 0;
                complete = 1;
            }
            break;
        case 2:
            controller->baseHingeAngle =
                InterpolateFloatWith4096Weight(controller->baseHingeAngle,
                                               OPPOSING_RETRACTION_YAW_TARGET,
                                               OPPOSING_RETRACTION_WEIGHT);
            controller->attachmentVerticalOffset =
                InterpolateFloatWith4096Weight(controller->attachmentVerticalOffset,
                                               OPPOSING_RETRACTION_HEIGHT_TARGET,
                                               OPPOSING_RETRACTION_WEIGHT);
            if ((f64)controller->baseHingeAngle <= OPPOSING_RETRACTION_YAW_LIMIT_TEST) {
                controller->baseHingeAngle = OPPOSING_RETRACTION_YAW_LIMIT;
                controller->attachmentVerticalOffset = 0;
                complete = 1;
            }
            break;
        case 3:
            controller->baseHingeAngle =
                InterpolateFloatWith4096Weight(controller->baseHingeAngle,
                                               SINGLE_HINGE_RETRACTION_YAW_TARGET,
                                               (f32)WEAPON_UPDATE_RETRACTION_INTERPOLATION_WEIGHT);
            if ((f64)controller->baseHingeAngle >= SINGLE_HINGE_RETRACTION_YAW_LIMIT_TEST) {
                controller->baseHingeAngle = SINGLE_HINGE_RETRACTION_YAW_LIMIT;
                complete = 1;
            }
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + SINGLE_HINGE_RETRACTION_TIP_STEP);
            if ((f64)controller->tipHingeAngle >= SINGLE_HINGE_RETRACTION_TIP_RESET) {
                controller->tipHingeAngle = 0;
                controller->secondaryTipHingeAngle = (f32)((f64)controller->secondaryTipHingeAngle +
                                                           SINGLE_HINGE_RETRACTION_TIP_STEP);
                if ((f64)controller->secondaryTipHingeAngle >
                    SINGLE_HINGE_RETRACTION_SECONDARY_LIMIT) {
                    controller->secondaryTipHingeAngle = 0;
                }
            }
            break;
        case 4:
            controller->tipHingeAngle = InterpolateFloatWith4096Weight(
                controller->tipHingeAngle, AIMED_RETRACTION_TIP_TARGET, AIMED_RETRACTION_WEIGHT);
            if ((f64)controller->tipHingeAngle > AIMED_RETRACTION_TIP_LIMIT_TEST) {
                controller->tipHingeAngle = AIMED_RETRACTION_TIP_LIMIT;
            }
            controller->secondaryTipHingeAngle =
                InterpolateFloatWith4096Weight(controller->secondaryTipHingeAngle,
                                               AIMED_RETRACTION_SECONDARY_TARGET,
                                               AIMED_RETRACTION_WEIGHT);
            if ((f64)controller->secondaryTipHingeAngle < AIMED_RETRACTION_SECONDARY_LIMIT_TEST) {
                controller->tipHingeAngle = AIMED_RETRACTION_FINAL_TIP;
                controller->secondaryTipHingeAngle = AIMED_RETRACTION_FINAL_SECONDARY;
                complete = 1;
            }
            controller->effect.aimed.direction[0] = racer->weaponAimDirection[0];
            controller->effect.aimed.direction[1] = racer->weaponAimDirection[1];
            controller->effect.aimed.direction[2] = racer->weaponAimDirection[2];
            break;
        }
        if (complete) {
            racer->nWeaponCode = controller->weaponType;
            racer->remainingWeaponShots =
                g_adWeaponActivationConfigurations[controller->weaponType].shotCount;
            racer->unrecoveredWeaponParameter =
                (f32)g_adWeaponActivationConfigurations[controller->weaponType]
                    .unrecoveredWeaponParameter;
            controller->phase = WEAPON_UPDATE_READY;
        }
        break;
    case WEAPON_UPDATE_READY:
        controller->unrecoveredAttachmentWeight =
            (f32)((f64)controller->unrecoveredAttachmentWeight - WEAPON_READY_UP_WEIGHT_STEP);
        if ((f64)controller->unrecoveredAttachmentWeight < WEAPON_READY_UP_WEIGHT_MINIMUM_TEST) {
            controller->unrecoveredAttachmentWeight = WEAPON_READY_UP_WEIGHT_MINIMUM;
        }
        scalar = __builtin_sqrtf(racer->velocity[0] * racer->velocity[0] +
                                 racer->velocity[1] * racer->velocity[1] +
                                 racer->velocity[2] * racer->velocity[2]);
        if (racer->weaponFireEvent) {
            racer->weaponActivityFrames = WEAPON_UPDATE_ACTIVITY_FRAMES;
            if (racer->remainingWeaponShots) {
                switch (controller->weaponType) {
                case 8:
                case 13:
                    controller->activeMountMask = 2;
                    break;
                case 9:
                case 14:
                    controller->activeMountMask = articulatedMasks[racer->remainingWeaponShots];
                    break;
                case 10:
                case 15:
                    controller->activeMountMask = singleHingeMasks[racer->remainingWeaponShots];
                    break;
                case 11:
                case 16:
                    controller->activeMountMask = opposingMasks[racer->remainingWeaponShots];
                    break;
                }
            } else {
                switch (controller->weaponType) {
                case 22:
                case 23:
                case 24:
                case 25:
                    controller->phase = WEAPON_UPDATE_LAUNCHING;
                    controller->transitionWeight = WEAPON_UPDATE_LAUNCH_DELAY;
                    break;
                case 4:
                    controller->phase = WEAPON_UPDATE_SWEEPING_BEAM;
                    controller->transitionWeight = WEAPON_UPDATE_SWEEP_DURATION;
                    controller->effect.beam.impactFlashState[0] = 0;
                    controller->effect.beam.impactFlashState[1] = 0;
                    controller->soundEffectHandle =
                        QueueCallbackSoundEffect(WEAPON_SOUND_SWEEP,
                                                 HandleAudibleTrackedSourceSound,
                                                 (u32)(unsigned long)racer,
                                                 0);
                    break;
                case 31:
                    controller->weaponType = 32;
                    break;
                case 32:
                    controller->phase = WEAPON_UPDATE_ACTIVE;
                    controller->transitionWeight = 0;
                    if (racer->storedPortalProgress == PORTAL_RETURN_DISABLED) {
                        racer->storedPortalProgress = racer->trackProbe.path.progress;
                    } else {
                        racer->storedPortalProgress = PORTAL_RETURN_DISABLED;
                    }
                    break;
                case 1:
                case 3:
                    controller->phase = WEAPON_UPDATE_ACTIVE;
                    controller->transitionWeight = 0;
                    break;
                case 26:
                    controller->phase = WEAPON_UPDATE_OPPOSING_PRIMARY;
                    controller->transitionWeight = WEAPON_UPDATE_OPPOSING_PRIMARY_DURATION;
                    controller->soundEffectHandle =
                        QueueCallbackSoundEffect(WEAPON_SOUND_OPPOSING_PRIMARY,
                                                 HandleAudibleTrackedSourceSound,
                                                 (u32)(unsigned long)racer,
                                                 0);
                    break;
                case 27:
                    controller->phase = WEAPON_UPDATE_OPPOSING_SECONDARY;
                    controller->transitionWeight = WEAPON_UPDATE_OPPOSING_SECONDARY_DURATION;
                    controller->soundEffectHandle =
                        QueueCallbackSoundEffect(WEAPON_SOUND_OPPOSING_SECONDARY,
                                                 HandleAudibleTrackedSourceSound,
                                                 (u32)(unsigned long)racer,
                                                 0);
                    break;
                case 2:
                    controller->transitionWeight = WEAPON_UPDATE_SPIN_DURATION;
                    controller->phase = WEAPON_UPDATE_SPINNING;
                    controller->soundEffectHandle =
                        QueueCallbackSoundEffect(WEAPON_SOUND_SPIN,
                                                 HandleTrackedSourceSpatialSound,
                                                 (u32)(unsigned long)racer,
                                                 0);
                    break;
                case 33:
                    controller->transitionWeight = WEAPON_UPDATE_CLOAK_DURATION;
                    controller->phase = WEAPON_UPDATE_CLOAKING;
                    controller->soundEffectHandle =
                        racer->soundRacerIndex < g_nRaceLocalPlayerCount ?
                            QueueCallbackSoundEffect(WEAPON_SOUND_CLOAK,
                                                     HandleTrackedSourceSpatialSound,
                                                     (u32)(unsigned long)racer,
                                                     0) :
                            -1;
                    break;
                case 28:
                    CreateRacerSpeedSiphonBeam(racer);
                    controller->phase = WEAPON_UPDATE_SPEED_SIPHON;
                    controller->activeMountMask = 0;
                    controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
                    controller->effect.aimed.targetDirection[0] = racer->weaponAimDirection[0];
                    controller->effect.aimed.targetDirection[1] = racer->weaponAimDirection[1];
                    controller->effect.aimed.targetDirection[2] = racer->weaponAimDirection[2];
                    controller->soundEffectHandle =
                        QueueCallbackSoundEffect(WEAPON_SOUND_SPEED_SIPHON,
                                                 HandleTrackedSourceSpatialSound,
                                                 (u32)(unsigned long)racer,
                                                 0);
                    break;
                default:
                    controller->phase = WEAPON_UPDATE_ACTIVE;
                    controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
                    controller->activeMountMask = 0;
                    controller->updateHingeMatrices = 1;
                    break;
                }
                racer->weaponFireEvent = 0;
            }
        }
        if (scalar > WEAPON_OSCILLATION_SPEED_LIMIT) {
            scalar = WEAPON_OSCILLATION_SPEED_LIMIT;
        }
        scalar =
            (f32)((f64)(WEAPON_OSCILLATION_SPEED_LIMIT - scalar) * WEAPON_OSCILLATION_SPEED_SCALE);
        memcpy(controller->renderable.position, racer->chassisEndpoints[1], sizeof(f32) * 3);
        controller->motionOscillationAngle =
            (controller->motionOscillationAngle + WEAPON_UPDATE_OSCILLATION_ANGLE_STEP) &
            WEAPON_UPDATE_ANGLE_MASK;
        controller->motionOscillation =
            (f32)((f64)((f32)sins(controller->motionOscillationAngle) * scalar) *
                  WEAPON_OSCILLATION_SINE_SCALE);
        switch (controller->weaponType) {
        case 4:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + SPINNING_MOUNT_DEPLOY_YAW_STEP);
            if (controller->baseHingeAngle >= SPINNING_MOUNT_YAW_PERIOD) {
                controller->baseHingeAngle -= SPINNING_MOUNT_YAW_PERIOD;
            }
            break;
        case 1:
            controller->baseHingeAngle += controller->attachmentVerticalOffset;
            controller->attachmentVerticalOffset =
                (f32)((f64)controller->attachmentVerticalOffset - RISING_READY_HEIGHT_STEP);
            if ((f64)controller->attachmentVerticalOffset <= RISING_READY_HEIGHT_LIMIT_TEST) {
                controller->attachmentVerticalOffset = RISING_READY_HEIGHT_RESET;
            }
            break;
        case 31:
        case 32:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + ROTATING_READY_YAW_STEP);
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + ROTATING_READY_TIP_STEP);
            controller->secondaryTipHingeAngle =
                (f32)((f64)controller->secondaryTipHingeAngle + ROTATING_READY_SECONDARY_STEP);
            break;
        case 26:
        case 27:
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + OPPOSING_READY_TIP_STEP);
            if ((f64)controller->tipHingeAngle >= OPPOSING_READY_TIP_LIMIT) {
                controller->tipHingeAngle = 0;
                controller->secondaryTipHingeAngle += OPPOSING_DEPLOY_SECONDARY_STEP;
                if (controller->secondaryTipHingeAngle > OPPOSING_DEPLOY_SECONDARY_LIMIT) {
                    controller->secondaryTipHingeAngle = 0;
                }
            }
            break;
        case 33:
            controller->baseHingeAngle += controller->tipHingeAngle;
            break;
        case 0:
        case 2:
        case 30:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + SIMPLE_MOUNT_YAW_STEP);
            break;
        case 3:
            controller->secondaryTipHingeAngle =
                (f32)((f64)controller->secondaryTipHingeAngle + RETRACTING_READY_SECONDARY_STEP);
            break;
        case 28:
            controller->effect.aimed.direction[0] = racer->weaponAimDirection[0];
            controller->effect.aimed.direction[1] = racer->weaponAimDirection[1];
            controller->effect.aimed.direction[2] = racer->weaponAimDirection[2];
            break;
        }
        break;
    case WEAPON_UPDATE_SWEEPING_BEAM:
        racer->weaponActivityFrames = WEAPON_UPDATE_ACTIVITY_FRAMES;
        if (controller->effect.beam.lengthScale[0] < SWEEP_LENGTH_GROWTH_LIMIT) {
            controller->effect.beam.lengthScale[0] =
                (f32)((f64)controller->effect.beam.lengthScale[0] + FIRST_SWEEP_LENGTH_STEP);
        }
        if (controller->effect.beam.lengthScale[1] < SWEEP_LENGTH_GROWTH_LIMIT) {
            controller->effect.beam.lengthScale[1] =
                (f32)((f64)controller->effect.beam.lengthScale[1] + SECOND_SWEEP_LENGTH_STEP);
        }
        impact[0] = racer->gravity.acceleration[0];
        impact[1] = racer->gravity.acceleration[1];
        impact[2] = racer->gravity.acceleration[2];
        CrossProductWithXAxisFallback(racer->weaponAimDirection, impact, direction);
        NormalizeVectorComponentsOrZero(&direction[0], &direction[1], &direction[2]);
        origin[0] = (f32)((f64)(racer->position[0] + controller->addedOffset[0]) +
                          (f64)direction[0] * FIRST_SWEEP_ORIGIN_OFFSET);
        origin[1] = (f32)((f64)(racer->position[1] + controller->addedOffset[1]) +
                          (f64)direction[1] * FIRST_SWEEP_ORIGIN_OFFSET);
        origin[2] = (f32)((f64)(racer->position[2] + controller->addedOffset[2]) +
                          (f64)direction[2] * FIRST_SWEEP_ORIGIN_OFFSET);
        endpoint[0] = (f32)((f64)origin[0] +
                            (f64)direction[0] * ((f64)controller->effect.beam.lengthScale[0] *
                                                 FIRST_SWEEP_WORLD_LENGTH_SCALE));
        endpoint[1] = (f32)((f64)origin[1] +
                            (f64)direction[1] * ((f64)controller->effect.beam.lengthScale[0] *
                                                 FIRST_SWEEP_WORLD_LENGTH_SCALE));
        endpoint[2] = (f32)((f64)origin[2] +
                            (f64)direction[2] * ((f64)controller->effect.beam.lengthScale[0] *
                                                 FIRST_SWEEP_WORLD_LENGTH_SCALE));
        hit = 0;
        controller->effect.beam.impactFlashState[0] = 0;
        for (i = 0; i < g_nCollisionRacerLimit; ++i) {
            WeaponUpdateRacerCandidate *other =
                (WeaponUpdateRacerCandidate *)&g_adRacerPhysicsStates[i];

            if (other == racer) {
                continue;
            }
            separation[0] = other->position[0] - origin[0];
            separation[1] = other->position[1] - origin[1];
            separation[2] = other->position[2] - origin[2];
            projectedDistance = DotProduct3(separation, direction);
            if ((f64)projectedDistance > 0.0 &&
                (f64)projectedDistance < (f64)controller->effect.beam.lengthScale[0] *
                                             FIRST_SWEEP_RACER_HIT_RANGE_SCALE) {
                separation[0] = direction[0] * projectedDistance + racer->position[0];
                separation[1] = direction[1] * projectedDistance + racer->position[1];
                separation[2] = direction[2] * projectedDistance + racer->position[2];
                separation[0] = other->position[0] - separation[0];
                separation[1] = other->position[1] - separation[1];
                separation[2] = other->position[2] - separation[2];
                distance =
                    __builtin_sqrtf(separation[0] * separation[0] + separation[1] * separation[1] +
                                    separation[2] * separation[2]);
                if ((f64)distance < FIRST_SWEEP_RACER_HIT_RADIUS) {
                    impact[0] = -direction[0];
                    impact[1] = -direction[1];
                    impact[2] = -direction[2];
                    ApplyRacerImpactDamage(
                        (RacerPhysicsStateCandidate *)other, impact, FIRST_SWEEP_IMPACT_DAMAGE);
                    scalar = (f32)((f64)other->health * FIRST_SWEEP_ENERGY_VELOCITY_SCALE);
                    other->velocity[0] *= scalar;
                    other->velocity[1] *= scalar;
                    other->velocity[2] *= scalar;
                    other->previousVelocity[0] *= scalar;
                    other->previousVelocity[1] *= scalar;
                    other->previousVelocity[2] *= scalar;
                    controller->effect.beam.lengthScale[0] =
                        (f32)(((f64)projectedDistance - FIRST_SWEEP_IMPACT_LENGTH_INSET) *
                              FIRST_SWEEP_IMPACT_LENGTH_SCALE);
                    controller->effect.beam.endPositions[0][0] =
                        (f32)((f64)origin[0] + (f64)direction[0] * FIRST_SWEEP_IMPACT_WORLD_SCALE *
                                                   (f64)controller->effect.beam.lengthScale[0]);
                    controller->effect.beam.endPositions[0][1] =
                        (f32)((f64)origin[1] + (f64)direction[1] * FIRST_SWEEP_IMPACT_WORLD_SCALE *
                                                   (f64)controller->effect.beam.lengthScale[0]);
                    controller->effect.beam.endPositions[0][2] =
                        (f32)((f64)origin[2] + (f64)direction[2] * FIRST_SWEEP_IMPACT_WORLD_SCALE *
                                                   (f64)controller->effect.beam.lengthScale[0]);
                    controller->effect.beam.impactFlashState[0] = FIRST_SWEEP_IMPACT_DAMAGE;
                    hit = 1;
                    break;
                }
            }
        }
        if (!hit && ResolveCurrentTrackSegmentCollision(origin, endpoint, impact)) {
            memcpy(controller->effect.beam.endPositions[0], endpoint, sizeof(f32) * 3);
            controller->effect.beam.impactFlashState[0] = FIRST_SWEEP_TRACK_IMPACT_FLASH;
            endpoint[0] -= origin[0];
            endpoint[1] -= origin[1];
            endpoint[2] -= origin[2];
            projectedDistance = __builtin_sqrtf(
                endpoint[0] * endpoint[0] + endpoint[1] * endpoint[1] + endpoint[2] * endpoint[2]);
            controller->effect.beam.lengthScale[0] =
                (f32)((f64)projectedDistance * FIRST_SWEEP_TRACK_LENGTH_SCALE);
            hit = 1;
        }
        if (hit) {
            controller->effect.beam.endPositions[0][0] +=
                (f32)(GenerateBoundedGameRandom(WEAPON_SWEEP_JITTER_RANGE) -
                      WEAPON_SWEEP_JITTER_OFFSET);
            controller->effect.beam.endPositions[0][1] +=
                (f32)(GenerateBoundedGameRandom(WEAPON_SWEEP_JITTER_RANGE) -
                      WEAPON_SWEEP_JITTER_OFFSET);
            controller->effect.beam.endPositions[0][2] +=
                (f32)(GenerateBoundedGameRandom(WEAPON_SWEEP_JITTER_RANGE) -
                      WEAPON_SWEEP_JITTER_OFFSET);
        }
        direction[0] = -direction[0];
        direction[1] = -direction[1];
        direction[2] = -direction[2];
        origin[0] = (f32)((f64)origin[0] + (f64)direction[0] * SECOND_SWEEP_ORIGIN_OFFSET);
        origin[1] = (f32)((f64)origin[1] + (f64)direction[1] * SECOND_SWEEP_ORIGIN_OFFSET);
        origin[2] = (f32)((f64)origin[2] + (f64)direction[2] * SECOND_SWEEP_ORIGIN_OFFSET);
        endpoint[0] = (f32)((f64)origin[0] +
                            (f64)direction[0] * ((f64)controller->effect.beam.lengthScale[1] *
                                                 SECOND_SWEEP_WORLD_LENGTH_SCALE));
        endpoint[1] = (f32)((f64)origin[1] +
                            (f64)direction[1] * ((f64)controller->effect.beam.lengthScale[1] *
                                                 SECOND_SWEEP_WORLD_LENGTH_SCALE));
        endpoint[2] = (f32)((f64)origin[2] +
                            (f64)direction[2] * ((f64)controller->effect.beam.lengthScale[1] *
                                                 SECOND_SWEEP_WORLD_LENGTH_SCALE));
        hit = 0;
        controller->effect.beam.impactFlashState[1] = 0;
        for (i = 0; i < g_nCollisionRacerLimit; ++i) {
            WeaponUpdateRacerCandidate *other =
                (WeaponUpdateRacerCandidate *)&g_adRacerPhysicsStates[i];

            if (other == racer) {
                continue;
            }
            separation[0] = other->position[0] - origin[0];
            separation[1] = other->position[1] - origin[1];
            separation[2] = other->position[2] - origin[2];
            projectedDistance = DotProduct3(separation, direction);
            if ((f64)projectedDistance > 0.0 &&
                (f64)projectedDistance < (f64)controller->effect.beam.lengthScale[1] *
                                             SECOND_SWEEP_RACER_HIT_RANGE_SCALE) {
                separation[0] = direction[0] * projectedDistance + racer->position[0];
                separation[1] = direction[1] * projectedDistance + racer->position[1];
                separation[2] = direction[2] * projectedDistance + racer->position[2];
                separation[0] = other->position[0] - separation[0];
                separation[1] = other->position[1] - separation[1];
                separation[2] = other->position[2] - separation[2];
                distance =
                    __builtin_sqrtf(separation[0] * separation[0] + separation[1] * separation[1] +
                                    separation[2] * separation[2]);
                if ((f64)distance < SECOND_SWEEP_RACER_HIT_RADIUS) {
                    impact[0] = -direction[0];
                    impact[1] = -direction[1];
                    impact[2] = -direction[2];
                    ApplyRacerImpactDamage(
                        (RacerPhysicsStateCandidate *)other, impact, SECOND_SWEEP_IMPACT_DAMAGE);
                    scalar = (f32)((f64)other->health * SECOND_SWEEP_ENERGY_VELOCITY_SCALE);
                    other->velocity[0] *= scalar;
                    other->velocity[1] *= scalar;
                    other->velocity[2] *= scalar;
                    other->previousVelocity[0] *= scalar;
                    other->previousVelocity[1] *= scalar;
                    other->previousVelocity[2] *= scalar;
                    controller->effect.beam.lengthScale[1] =
                        (f32)(((f64)projectedDistance - SECOND_SWEEP_IMPACT_LENGTH_INSET) *
                              SECOND_SWEEP_IMPACT_LENGTH_SCALE);
                    controller->effect.beam.endPositions[1][0] =
                        (f32)((f64)origin[0] + (f64)direction[0] * SECOND_SWEEP_IMPACT_WORLD_SCALE *
                                                   (f64)controller->effect.beam.lengthScale[1]);
                    controller->effect.beam.endPositions[1][1] =
                        (f32)((f64)origin[1] + (f64)direction[1] * SECOND_SWEEP_IMPACT_WORLD_SCALE *
                                                   (f64)controller->effect.beam.lengthScale[1]);
                    controller->effect.beam.endPositions[1][2] =
                        (f32)((f64)origin[2] + (f64)direction[2] * SECOND_SWEEP_IMPACT_WORLD_SCALE *
                                                   (f64)controller->effect.beam.lengthScale[1]);
                    controller->effect.beam.impactFlashState[1] = SECOND_SWEEP_IMPACT_DAMAGE;
                    hit = 1;
                    break;
                }
            }
        }
        if (!hit && ResolveCurrentTrackSegmentCollision(origin, endpoint, impact)) {
            memcpy(controller->effect.beam.endPositions[1], endpoint, sizeof(f32) * 3);
            controller->effect.beam.impactFlashState[1] = SECOND_SWEEP_TRACK_IMPACT_FLASH;
            endpoint[0] -= origin[0];
            endpoint[1] -= origin[1];
            endpoint[2] -= origin[2];
            projectedDistance = __builtin_sqrtf(
                endpoint[0] * endpoint[0] + endpoint[1] * endpoint[1] + endpoint[2] * endpoint[2]);
            controller->effect.beam.lengthScale[1] =
                (f32)((f64)projectedDistance * SECOND_SWEEP_TRACK_LENGTH_SCALE);
            hit = 1;
        }
        if (hit) {
            controller->effect.beam.endPositions[1][0] +=
                (f32)(GenerateBoundedGameRandom(WEAPON_SWEEP_JITTER_RANGE) -
                      WEAPON_SWEEP_JITTER_OFFSET);
            controller->effect.beam.endPositions[1][1] +=
                (f32)(GenerateBoundedGameRandom(WEAPON_SWEEP_JITTER_RANGE) -
                      WEAPON_SWEEP_JITTER_OFFSET);
            controller->effect.beam.endPositions[1][2] +=
                (f32)(GenerateBoundedGameRandom(WEAPON_SWEEP_JITTER_RANGE) -
                      WEAPON_SWEEP_JITTER_OFFSET);
        }
        controller->baseHingeAngle =
            (f32)((f64)controller->baseHingeAngle + SWEEPING_BEAM_YAW_STEP);
        if (controller->baseHingeAngle >= SWEEPING_BEAM_YAW_PERIOD) {
            controller->baseHingeAngle -= SWEEPING_BEAM_YAW_PERIOD;
        }
        if (--controller->transitionWeight == 0) {
            if (controller->soundEffectHandle >= 0) {
                ClearSoundEffectUserData(controller->soundEffectHandle);
                controller->soundEffectHandle = -1;
            }
            controller->phase = WEAPON_UPDATE_ACTIVE;
            controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
            controller->activeMountMask = 0;
            racer->weaponFireEvent = 0;
            controller->updateHingeMatrices = 1;
        }
        break;
    case WEAPON_UPDATE_LAUNCHING:
        anyActive = 0;
        hingeLimit = WEAPON_LAUNCHER_INITIAL_HINGE_LIMIT;
        for (i = 0; i < WEAPON_UPDATE_MOUNT_SLOT_COUNT; ++i) {
            switch (controller->effect.launcher.slotStates[i]) {
            case WEAPON_LAUNCHER_SLOT_QUEUED:
                anyActive = 1;
                break;
            case WEAPON_LAUNCHER_SLOT_WAITING:
                if (controller->transitionWeight) {
                    --controller->transitionWeight;
                } else {
                    controller->effect.launcher.slotStates[i] = WEAPON_LAUNCHER_SLOT_ADVANCING;
                }
                break;
            case WEAPON_LAUNCHER_SLOT_ADVANCING:
                anyActive = 1;
                if (i & 1) {
                    controller->effect.launcher.retractionOffsets[1] =
                        (f32)((f64)controller->effect.launcher.retractionOffsets[1] -
                              LAUNCHER_RETRACTION_STEP);
                    if (controller->secondaryTipHingeAngle < (f32)hingeLimit) {
                        controller->secondaryTipHingeAngle =
                            (f32)((f64)controller->secondaryTipHingeAngle +
                                  LAUNCHER_HINGE_AND_COVER_STEP);
                    } else {
                        controller->secondaryTipHingeAngle = (f32)hingeLimit;
                        controller->effect.launcher.slotStates[i] = WEAPON_LAUNCHER_SLOT_OPENING;
                        controller->effect.launcher.retractionOffsets[1] = 0;
                        controller->effect.launcher.unrecoveredEmissionFrames[1] =
                            ODD_LAUNCHER_EMISSION_FRAMES;
                        impact[0] = ODD_LAUNCHER_PROJECTILE_OFFSET_X;
                        impact[1] = ODD_LAUNCHER_PROJECTILE_OFFSET_Y;
                        impact[2] = ODD_LAUNCHER_PROJECTILE_OFFSET_Z;
                        CreateBallisticRacerProjectile(racer,
                                                       controller->renderable.position,
                                                       impact,
                                                       controller->baseHingeAngle);
                        racer->weaponActivityFrames = WEAPON_UPDATE_ACTIVITY_FRAMES;
                    }
                } else {
                    controller->effect.launcher.retractionOffsets[0] =
                        (f32)((f64)controller->effect.launcher.retractionOffsets[0] -
                              LAUNCHER_RETRACTION_STEP);
                    if (controller->tipHingeAngle > (f32)-hingeLimit) {
                        controller->tipHingeAngle =
                            (f32)((f64)controller->tipHingeAngle - LAUNCHER_HINGE_AND_COVER_STEP);
                    } else {
                        controller->tipHingeAngle = (f32)-hingeLimit;
                        controller->effect.launcher.slotStates[i] = WEAPON_LAUNCHER_SLOT_OPENING;
                        controller->effect.launcher.retractionOffsets[0] = 0;
                        controller->effect.launcher.unrecoveredEmissionFrames[0] =
                            EVEN_LAUNCHER_EMISSION_FRAMES;
                        impact[0] = EVEN_LAUNCHER_PROJECTILE_OFFSET_X;
                        impact[1] = EVEN_LAUNCHER_PROJECTILE_OFFSET_Y;
                        impact[2] = EVEN_LAUNCHER_PROJECTILE_OFFSET_Z;
                        CreateBallisticRacerProjectile(racer,
                                                       controller->renderable.position,
                                                       impact,
                                                       controller->baseHingeAngle);
                        racer->weaponActivityFrames = WEAPON_UPDATE_ACTIVITY_FRAMES;
                    }
                }
                break;
            case WEAPON_LAUNCHER_SLOT_OPENING:
                anyActive = 1;
                if (i & 1) {
                    controller->effect.launcher.coverOffsets[1] =
                        (f32)((f64)controller->effect.launcher.coverOffsets[1] -
                              ODD_LAUNCHER_COVER_OPEN_STEP);
                    if ((f64)controller->effect.launcher.coverOffsets[1] <=
                        ODD_LAUNCHER_COVER_OPEN_LIMIT_TEST) {
                        controller->effect.launcher.coverOffsets[1] = ODD_LAUNCHER_COVER_OPEN_LIMIT;
                        controller->effect.launcher.slotStates[i] = WEAPON_LAUNCHER_SLOT_CLOSING;
                        controller->effect.launcher.unrecoveredEmissionFrames[1] = 0;
                    }
                } else {
                    controller->effect.launcher.coverOffsets[0] =
                        (f32)((f64)controller->effect.launcher.coverOffsets[0] -
                              EVEN_LAUNCHER_COVER_OPEN_STEP);
                    if ((f64)controller->effect.launcher.coverOffsets[0] <=
                        EVEN_LAUNCHER_COVER_OPEN_LIMIT_TEST) {
                        controller->effect.launcher.coverOffsets[0] =
                            EVEN_LAUNCHER_COVER_OPEN_LIMIT;
                        controller->effect.launcher.slotStates[i] = WEAPON_LAUNCHER_SLOT_CLOSING;
                        controller->effect.launcher.unrecoveredEmissionFrames[0] = 0;
                    }
                }
                break;
            case WEAPON_LAUNCHER_SLOT_CLOSING:
                anyActive = 1;
                if (i & 1) {
                    controller->effect.launcher.coverOffsets[1] =
                        (f32)((f64)controller->effect.launcher.coverOffsets[1] +
                              LAUNCHER_HINGE_AND_COVER_STEP);
                    if ((f64)controller->effect.launcher.coverOffsets[1] >= 0.0) {
                        controller->effect.launcher.coverOffsets[1] = 0;
                        controller->effect.launcher.slotStates[i] =
                            WEAPON_UPDATE_MOUNT_SLOT_INACTIVE;
                        if (controller->effect.launcher.slotStates[i + 2] ==
                            WEAPON_LAUNCHER_SLOT_QUEUED) {
                            controller->effect.launcher.slotStates[i + 2] =
                                WEAPON_LAUNCHER_SLOT_ADVANCING;
                        }
                        controller->effect.launcher.retractionOffsets[1] =
                            ODD_LAUNCHER_RETRACTION_RESET;
                    }
                } else {
                    controller->effect.launcher.coverOffsets[0] =
                        (f32)((f64)controller->effect.launcher.coverOffsets[0] +
                              LAUNCHER_HINGE_AND_COVER_STEP);
                    if ((f64)controller->effect.launcher.coverOffsets[0] >= 0.0) {
                        controller->effect.launcher.coverOffsets[0] = 0;
                        controller->effect.launcher.slotStates[i] =
                            WEAPON_UPDATE_MOUNT_SLOT_INACTIVE;
                        if (controller->effect.launcher.slotStates[i + 2] ==
                            WEAPON_LAUNCHER_SLOT_QUEUED) {
                            controller->effect.launcher.slotStates[i + 2] =
                                WEAPON_LAUNCHER_SLOT_ADVANCING;
                        }
                        controller->effect.launcher.retractionOffsets[0] =
                            EVEN_LAUNCHER_RETRACTION_RESET;
                    }
                }
                break;
            case WEAPON_UPDATE_MOUNT_SLOT_INACTIVE:
                break;
            }
            if (i & 1) {
                hingeLimit += WEAPON_LAUNCHER_HINGE_LIMIT_STEP;
            }
        }
        if (!anyActive) {
            controller->phase = WEAPON_UPDATE_ACTIVE;
            racer->weaponFireEvent = 0;
            controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
        }
        break;
    case WEAPON_UPDATE_OPPOSING_PRIMARY:
    case WEAPON_UPDATE_OPPOSING_SECONDARY:
        racer->weaponActivityFrames = WEAPON_UPDATE_ACTIVITY_FRAMES;
        if (--controller->transitionWeight == 0) {
            if (controller->soundEffectHandle >= 0) {
                ClearSoundEffectUserData(controller->soundEffectHandle);
                controller->soundEffectHandle = -1;
            }
            controller->phase = WEAPON_UPDATE_ACTIVE;
            racer->weaponFireEvent = 0;
            controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
        }
        controller->tipHingeAngle =
            (f32)((f64)controller->tipHingeAngle + OPPOSING_ACTIVE_TIP_STEP);
        if ((f64)controller->tipHingeAngle >= OPPOSING_ACTIVE_TIP_LIMIT) {
            controller->tipHingeAngle = 0;
            controller->secondaryTipHingeAngle += OPPOSING_DEPLOY_SECONDARY_STEP;
            if (controller->secondaryTipHingeAngle > OPPOSING_DEPLOY_SECONDARY_LIMIT) {
                controller->secondaryTipHingeAngle = 0;
            }
        }
        break;
    case WEAPON_UPDATE_SPINNING:
        racer->weaponActivityFrames = WEAPON_UPDATE_ACTIVITY_FRAMES;
        controller->baseHingeAngle =
            (f32)((f64)controller->baseHingeAngle + SPINNING_ACTIVE_YAW_STEP);
        if (--controller->transitionWeight == 0) {
            if (controller->soundEffectHandle >= 0) {
                ClearSoundEffectUserData(controller->soundEffectHandle);
                controller->soundEffectHandle = -1;
            }
            controller->phase = WEAPON_UPDATE_ACTIVE;
            racer->weaponFireEvent = 0;
            controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
        }
        break;
    case WEAPON_UPDATE_CLOAKING:
        racer->weaponActivityFrames = WEAPON_UPDATE_ACTIVITY_FRAMES;
        if (controller->transitionWeight < WEAPON_UPDATE_CLOAK_FADE_FRAMES) {
            racer->transparency -= WEAPON_UPDATE_CLOAK_OPACITY_STEP;
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle - CLOAK_FADE_OUT_TIP_STEP);
            if (racer->transparency < 0) {
                racer->transparency = 0;
                controller->tipHingeAngle = CLOAK_FADE_OUT_TIP_RESET;
            }
        } else if (racer->transparency < WEAPON_UPDATE_CLOAK_MAXIMUM) {
            racer->transparency += WEAPON_UPDATE_CLOAK_OPACITY_STEP;
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + CLOAK_FADE_IN_TIP_STEP);
            if (racer->transparency > WEAPON_UPDATE_CLOAK_MAXIMUM) {
                racer->transparency = WEAPON_UPDATE_CLOAK_MAXIMUM;
            }
        }
        if (--controller->transitionWeight == 0) {
            if (controller->soundEffectHandle >= 0) {
                ClearSoundEffectUserData(controller->soundEffectHandle);
                controller->soundEffectHandle = -1;
            }
            controller->phase = WEAPON_UPDATE_ACTIVE;
            controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
            racer->weaponFireEvent = 0;
            racer->transparency = 0;
        }
        controller->baseHingeAngle += controller->tipHingeAngle;
        controller->secondaryTipHingeAngle =
            (f32)((f64)controller->secondaryTipHingeAngle + CLOAK_ACTIVE_SECONDARY_STEP);
        break;
    case WEAPON_UPDATE_SPEED_SIPHON:
        racer->weaponActivityFrames = WEAPON_UPDATE_ACTIVITY_FRAMES;
        controller->effect.aimed.direction[0] =
            InterpolateFloatWith4096Weight(controller->effect.aimed.direction[0],
                                           controller->effect.aimed.targetDirection[0],
                                           SPEED_SIPHON_DIRECTION_INTERPOLATION_WEIGHT);
        controller->effect.aimed.direction[1] =
            InterpolateFloatWith4096Weight(controller->effect.aimed.direction[1],
                                           controller->effect.aimed.targetDirection[1],
                                           SPEED_SIPHON_DIRECTION_INTERPOLATION_WEIGHT);
        controller->effect.aimed.direction[2] =
            InterpolateFloatWith4096Weight(controller->effect.aimed.direction[2],
                                           controller->effect.aimed.targetDirection[2],
                                           SPEED_SIPHON_DIRECTION_INTERPOLATION_WEIGHT);
        break;
    case WEAPON_UPDATE_ACTIVE:
        racer->weaponActiveFrames += WEAPON_UPDATE_ACTIVE_FRAME_STEP;
        switch (controller->weaponType) {
        case 0:
        case 30:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + LARGE_MOUNT_RELEASE_YAW_STEP);
            if ((f64)controller->tipHingeAngle < LARGE_MOUNT_RELEASE_TIP_LIMIT) {
                controller->tipHingeAngle =
                    (f32)((f64)controller->tipHingeAngle + LARGE_MOUNT_RELEASE_TIP_STEP);
            } else {
                controller->tipHingeAngle = LARGE_MOUNT_RELEASE_FINAL_TIP;
                if ((f64)controller->attachmentVerticalOffset > LARGE_MOUNT_RELEASE_HEIGHT_LIMIT) {
                    controller->attachmentVerticalOffset =
                        (f32)((f64)controller->attachmentVerticalOffset -
                              LARGE_MOUNT_RELEASE_HEIGHT_STEP);
                } else {
                    controller->phase = WEAPON_UPDATE_DETACHED;
                    controller->attachmentVerticalOffset = LARGE_MOUNT_RELEASE_FINAL_HEIGHT;
                }
            }
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            if ((f64)controller->baseHingeAngle > FIXED_MOUNT_RELEASE_ANGLE_LIMIT) {
                controller->baseHingeAngle =
                    (f32)((f64)controller->baseHingeAngle - FIXED_MOUNT_RELEASE_ANGLE_STEP);
                controller->tipHingeAngle =
                    (f32)((f64)controller->tipHingeAngle - FIXED_MOUNT_RELEASE_ANGLE_STEP);
            } else {
                controller->phase = WEAPON_UPDATE_DETACHED;
                controller->baseHingeAngle = FIXED_MOUNT_RELEASE_FINAL_ANGLE;
                controller->tipHingeAngle = FIXED_MOUNT_RELEASE_FINAL_ANGLE;
            }
            break;
        case 4:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + RISING_MOUNT_RELEASE_YAW_STEP);
            controller->tipHingeAngle =
                InterpolateFloatWith4096Weight(controller->tipHingeAngle,
                                               RISING_MOUNT_RELEASE_TIP_TARGET,
                                               RISING_MOUNT_RELEASE_WEIGHT);
            controller->attachmentVerticalOffset =
                InterpolateFloatWith4096Weight(controller->attachmentVerticalOffset,
                                               RISING_MOUNT_RELEASE_HEIGHT_TARGET,
                                               RISING_MOUNT_RELEASE_WEIGHT);
            if ((f64)controller->tipHingeAngle <= RISING_MOUNT_RELEASE_TIP_LIMIT_TEST) {
                controller->phase = WEAPON_UPDATE_DETACHED;
                controller->tipHingeAngle = RISING_MOUNT_RELEASE_FINAL_TIP;
                controller->attachmentVerticalOffset = RISING_MOUNT_RELEASE_FINAL_HEIGHT;
            }
            break;
        case 22:
        case 23:
        case 24:
        case 25:
            controller->baseHingeAngle = InterpolateFloatWith4096Weight(
                controller->baseHingeAngle, LAUNCHER_RELEASE_YAW_TARGET, LAUNCHER_RELEASE_WEIGHT);
            controller->attachmentVerticalOffset =
                InterpolateFloatWith4096Weight(controller->attachmentVerticalOffset,
                                               LAUNCHER_RELEASE_HEIGHT_TARGET,
                                               LAUNCHER_RELEASE_WEIGHT);
            if ((f64)controller->baseHingeAngle >= LAUNCHER_RELEASE_YAW_LIMIT_TEST) {
                controller->phase = WEAPON_UPDATE_DETACHED;
                controller->baseHingeAngle = LAUNCHER_RELEASE_FINAL_YAW;
                controller->attachmentVerticalOffset = LAUNCHER_RELEASE_FINAL_HEIGHT;
            }
            break;
        case 1:
            controller->tipHingeAngle =
                InterpolateFloatWith4096Weight(controller->tipHingeAngle,
                                               RISING_READY_RELEASE_TIP_TARGET,
                                               WEAPON_UPDATE_RISING_RELEASE_TIP_WEIGHT);
            controller->secondaryTipHingeAngle =
                InterpolateFloatWith4096Weight(controller->secondaryTipHingeAngle,
                                               0,
                                               WEAPON_UPDATE_RISING_RELEASE_SECONDARY_WEIGHT);
            controller->transitionWeight += WEAPON_UPDATE_RISING_RELEASE_TRANSITION_STEP;
            controller->attachmentVerticalOffset =
                InterpolateFloatWith4096Weight(RISING_READY_RELEASE_HEIGHT_START,
                                               RISING_READY_RELEASE_HEIGHT_END,
                                               (f32)controller->transitionWeight);
            if (controller->transitionWeight >= WEAPON_UPDATE_LINEAR_INTERPOLATION_MAXIMUM) {
                controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
                controller->phase = WEAPON_UPDATE_DETACHED;
                controller->attachmentVerticalOffset = RISING_READY_RELEASE_HEIGHT_END;
            }
            controller->baseHingeAngle += controller->attachmentVerticalOffset;
            break;
        case 32:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + ROTATING_RELEASE_YAW_STEP);
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + ROTATING_RELEASE_TIP_STEP);
            controller->secondaryTipHingeAngle =
                (f32)((f64)controller->secondaryTipHingeAngle + ROTATING_RELEASE_SECONDARY_STEP);
            controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
            controller->phase = WEAPON_UPDATE_DETACHED;
            break;
        case 26:
        case 27:
            controller->baseHingeAngle =
                (f32)InterpolateIntegersFixed12((s32)controller->baseHingeAngle,
                                                WEAPON_UPDATE_OPPOSING_RELEASE_YAW_TARGET,
                                                WEAPON_UPDATE_INTEGER_RELEASE_WEIGHT);
            if ((f64)controller->baseHingeAngle <= 0.0) {
                controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
                controller->baseHingeAngle = 0;
                controller->phase = WEAPON_UPDATE_DETACHED;
            }
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + OPPOSING_RELEASE_TIP_STEP);
            if ((f64)controller->tipHingeAngle >= OPPOSING_RELEASE_TIP_LIMIT) {
                controller->tipHingeAngle = 0;
                controller->secondaryTipHingeAngle += OPPOSING_RELEASE_SECONDARY_STEP;
                if (controller->secondaryTipHingeAngle > OPPOSING_RELEASE_SECONDARY_LIMIT) {
                    controller->secondaryTipHingeAngle = 0;
                }
            }
            break;
        case 3:
            controller->secondaryTipHingeAngle = (f32)((f64)controller->secondaryTipHingeAngle +
                                                       ROTATING_BEAM_RELEASE_SECONDARY_STEP);
            controller->transitionWeight += WEAPON_UPDATE_ROTATING_BEAM_TRANSITION_STEP;
            controller->baseHingeAngle =
                InterpolateFloatWith4096Weight(ROTATING_BEAM_RELEASE_YAW_START,
                                               ROTATING_BEAM_RELEASE_YAW_END,
                                               (f32)controller->transitionWeight);
            controller->tipHingeAngle = InterpolateFloatWith4096Weight(
                0, ROTATING_BEAM_RELEASE_TIP_END, (f32)controller->transitionWeight);
            controller->attachmentVerticalOffset =
                InterpolateFloatWith4096Weight(ROTATING_BEAM_RELEASE_HEIGHT_START,
                                               ROTATING_BEAM_RELEASE_HEIGHT_END,
                                               (f32)controller->transitionWeight);
            if (controller->transitionWeight >= WEAPON_UPDATE_LINEAR_INTERPOLATION_MAXIMUM) {
                controller->transitionWeight = WEAPON_UPDATE_LINEAR_INTERPOLATION_MAXIMUM;
                if ((f64)controller->effect.rotatingBeam.elapsedFrames == 0.0) {
                    UpdateVerticallySeparatedWeaponMounts(controller);
                    SpawnSurfaceAlignedRotatingBeam(
                        racer, racer->weaponMountPositions[0], racer->weaponMountPositions[1]);
                }
                controller->effect.rotatingBeam.elapsedFrames =
                    (f32)((f64)controller->effect.rotatingBeam.elapsedFrames +
                          ROTATING_BEAM_ELAPSED_STEP);
                if (controller->effect.rotatingBeam.elapsedFrames >=
                    ROTATING_BEAM_RELEASE_YAW_END) {
                    controller->phase = WEAPON_UPDATE_DETACHED;
                    controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
                }
            }
            break;
        case 33:
            controller->baseHingeAngle += controller->tipHingeAngle;
            controller->phase = WEAPON_UPDATE_DETACHED;
            controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
            break;
        case 28:
            controller->tipHingeAngle =
                (f32)InterpolateIntegersFixed12((s32)controller->tipHingeAngle,
                                                WEAPON_UPDATE_AIMED_RELEASE_TIP_TARGET,
                                                WEAPON_UPDATE_INTEGER_RELEASE_WEIGHT);
            if ((f64)controller->tipHingeAngle > AIMED_RELEASE_TIP_LIMIT_TEST) {
                controller->tipHingeAngle = AIMED_RELEASE_FINAL_TIP;
            }
            controller->secondaryTipHingeAngle =
                (f32)InterpolateIntegersFixed12((s32)controller->secondaryTipHingeAngle,
                                                WEAPON_UPDATE_AIMED_RELEASE_SECONDARY_TARGET,
                                                WEAPON_UPDATE_INTEGER_RELEASE_WEIGHT);
            if ((f64)controller->secondaryTipHingeAngle > AIMED_RELEASE_SECONDARY_LIMIT_TEST) {
                controller->phase = WEAPON_UPDATE_DETACHED;
                controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
                controller->secondaryTipHingeAngle = AIMED_RELEASE_FINAL_SECONDARY;
            }
            controller->effect.aimed.direction[0] =
                InterpolateFloatWith4096Weight(controller->effect.aimed.direction[0],
                                               racer->weaponAimDirection[0],
                                               AIMED_RELEASE_DIRECTION_WEIGHT);
            controller->effect.aimed.direction[1] =
                InterpolateFloatWith4096Weight(controller->effect.aimed.direction[1],
                                               racer->weaponAimDirection[1],
                                               AIMED_RELEASE_DIRECTION_WEIGHT);
            controller->effect.aimed.direction[2] =
                InterpolateFloatWith4096Weight(controller->effect.aimed.direction[2],
                                               racer->weaponAimDirection[2],
                                               AIMED_RELEASE_DIRECTION_WEIGHT);
            break;
        default:
            controller->phase = WEAPON_UPDATE_DETACHED;
            break;
        }
        if (controller->phase == WEAPON_UPDATE_DETACHED) {
            scalar = WEAPON_DETACHMENT_INITIAL_SPEED;
            controller->detachmentVelocity[0] = racer->weaponAimDirection[0] * scalar;
            controller->detachmentVelocity[1] = racer->weaponAimDirection[1] * scalar;
            controller->detachmentVelocity[2] = racer->weaponAimDirection[2] * scalar;
            controller->deploymentOffset[0] = 0;
            controller->deploymentOffset[1] = 0;
            controller->deploymentOffset[2] = 0;
            if (racer->soundRacerIndex < g_nRaceLocalPlayerCount) {
                PlayRacerSpatialSound((RacerPhysicsStateCandidate *)racer, WEAPON_SOUND_DETACHMENT);
            }
        }
        break;
    case WEAPON_UPDATE_DETACHED:
        racer->weaponActiveFrames += WEAPON_UPDATE_ACTIVE_FRAME_STEP;
        switch (controller->weaponType) {
        case 1:
            controller->baseHingeAngle += controller->attachmentVerticalOffset;
            break;
        case 32:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + ROTATING_DETACHED_YAW_STEP);
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + ROTATING_DETACHED_TIP_STEP);
            controller->secondaryTipHingeAngle =
                (f32)((f64)controller->secondaryTipHingeAngle + ROTATING_DETACHED_SECONDARY_STEP);
            break;
        case 26:
        case 27:
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + OPPOSING_DETACHED_TIP_STEP);
            if ((f64)controller->tipHingeAngle >= OPPOSING_DETACHED_TIP_LIMIT) {
                controller->tipHingeAngle = 0;
                controller->secondaryTipHingeAngle += OPPOSING_DETACHED_SECONDARY_STEP;
                if (controller->secondaryTipHingeAngle > OPPOSING_DETACHED_SECONDARY_LIMIT) {
                    controller->secondaryTipHingeAngle = 0;
                }
            }
            break;
        case 2:
        case 4:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + SPINNING_DETACHED_YAW_STEP);
            break;
        case 33:
            controller->baseHingeAngle += controller->tipHingeAngle;
            break;
        case 3:
            controller->secondaryTipHingeAngle = (f32)((f64)controller->secondaryTipHingeAngle +
                                                       ROTATING_BEAM_DETACHED_SECONDARY_STEP);
            break;
        case 29:
            controller->baseHingeAngle =
                InterpolateFloatWith4096Weight(ANIMATED_DETACHED_ANGLE_START,
                                               ANIMATED_DETACHED_YAW_END,
                                               (f32)(controller->transitionWeight >> 3));
            controller->tipHingeAngle =
                InterpolateFloatWith4096Weight(ANIMATED_DETACHED_ANGLE_START,
                                               ANIMATED_DETACHED_TIP_END,
                                               (f32)(controller->transitionWeight >> 3));
            break;
        case 28:
            controller->effect.aimed.direction[0] =
                InterpolateFloatWith4096Weight(controller->effect.aimed.direction[0],
                                               racer->weaponAimDirection[0],
                                               AIMED_DETACHED_DIRECTION_WEIGHT);
            controller->effect.aimed.direction[1] =
                InterpolateFloatWith4096Weight(controller->effect.aimed.direction[1],
                                               racer->weaponAimDirection[1],
                                               AIMED_DETACHED_DIRECTION_WEIGHT);
            controller->effect.aimed.direction[2] =
                InterpolateFloatWith4096Weight(controller->effect.aimed.direction[2],
                                               racer->weaponAimDirection[2],
                                               AIMED_DETACHED_DIRECTION_WEIGHT);
            break;
        }
        controller->unrecoveredAttachmentWeight =
            (f32)((f64)controller->unrecoveredAttachmentWeight - WEAPON_DETACHED_UP_WEIGHT_STEP);
        if (controller->transitionWeight >= 0) {
            controller->transitionWeight -= WEAPON_UPDATE_DETACHMENT_WEIGHT_STEP;
        } else {
            controller->phase = WEAPON_UPDATE_IDLE;
            racer->weaponActivityFrames = 0;
            racer->weaponActiveFrames = 0;
        }
        controller->deploymentOffset[0] += controller->detachmentVelocity[0];
        controller->deploymentOffset[1] += controller->detachmentVelocity[1];
        controller->deploymentOffset[2] += controller->detachmentVelocity[2];
        controller->detachmentVelocity[0] -=
            racer->gravity.acceleration[0] * WEAPON_DETACHED_GRAVITY_SCALE;
        controller->detachmentVelocity[1] -=
            racer->gravity.acceleration[1] * WEAPON_DETACHED_GRAVITY_SCALE;
        controller->detachmentVelocity[2] -=
            racer->gravity.acceleration[2] * WEAPON_DETACHED_GRAVITY_SCALE;
        break;
    }
    targetX = -racer->gravity.acceleration[0];
    targetY = -racer->gravity.acceleration[1];
    targetZ = -racer->gravity.acceleration[2];
    NormalizeVectorComponentsUnchecked(&targetX, &targetY, &targetZ);
    targetX = (f32)((f64)(targetX - racer->upVector[0]) * WEAPON_UP_DIRECTION_BLEND +
                    (f64)racer->upVector[0]);
    targetY = (f32)((f64)(targetY - racer->upVector[1]) * WEAPON_UP_DIRECTION_BLEND +
                    (f64)racer->upVector[1]);
    targetZ = (f32)((f64)(targetZ - racer->upVector[2]) * WEAPON_UP_DIRECTION_BLEND +
                    (f64)racer->upVector[2]);
    controller->upVector[0] = InterpolateFloatWith4096Weight(
        controller->upVector[0], targetX, WEAPON_UP_INTERPOLATION_WEIGHT);
    controller->upVector[1] = InterpolateFloatWith4096Weight(
        controller->upVector[1], targetY, WEAPON_UP_INTERPOLATION_WEIGHT);
    controller->upVector[2] = InterpolateFloatWith4096Weight(
        controller->upVector[2], targetZ, WEAPON_UP_INTERPOLATION_WEIGHT);
    if (controller->phase != WEAPON_UPDATE_IDLE) {
        scalar = WEAPON_OFFSET_INTERPOLATION_WEIGHT;
        addedForward = 0;
        switch (controller->weaponType) {
        case 0:
        case 30:
            addedUp = LARGE_MOUNT_ADDED_UP;
            addedForward = LARGE_MOUNT_ADDED_FORWARD;
            break;
        case 1:
        case 2:
        case 3:
        case 31:
        case 32:
            addedUp = COMPACT_MOUNT_ADDED_UP;
            addedForward = COMPACT_MOUNT_ADDED_FORWARD;
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 26:
        case 28:
        case 33:
            addedUp = STANDARD_MOUNT_ADDED_UP;
            break;
        case 27:
            addedUp = OPPOSING_MOUNT_ADDED_UP;
            break;
        case 4:
            addedUp = (f32)((f64)controller->attachmentVerticalOffset + RISING_MOUNT_ADDED_UP);
            break;
        case 22:
        case 23:
        case 24:
        case 25:
            addedUp = (f32)((f64)controller->attachmentVerticalOffset + LAUNCHER_ADDED_UP);
            addedForward = LAUNCHER_ADDED_FORWARD;
            break;
        case 29:
            addedUp = ANIMATED_MOUNT_ADDED_UP;
            addedForward = ANIMATED_MOUNT_ADDED_FORWARD;
            break;
        default:
            scalar = 0;
            addedUp = 0;
            break;
        }
        targetX = racer->upVector[0] * addedUp - racer->weaponAimDirection[0] * addedForward;
        targetY = racer->upVector[1] * addedUp - racer->weaponAimDirection[1] * addedForward;
        targetZ = racer->upVector[2] * addedUp - racer->weaponAimDirection[2] * addedForward;
        controller->addedOffset[0] =
            InterpolateFloatWith4096Weight(controller->addedOffset[0], targetX, scalar);
        controller->addedOffset[1] =
            InterpolateFloatWith4096Weight(controller->addedOffset[1], targetY, scalar);
        controller->addedOffset[2] =
            InterpolateFloatWith4096Weight(controller->addedOffset[2], targetZ, scalar);
    }
}
