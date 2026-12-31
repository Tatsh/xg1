#include "n64/weapon/weaponupdate.h"

#include "common/random.h"
#include "common/vector.h"
#include "n64/effect/rotatingbeamcreate.h"
#include "n64/graphics/lighting.h"
#include "n64/graphics/matrix.h"
#include "n64/race/camera.h"
#include "n64/race/racer.h"
#include "n64/race/racerreset.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/scene/scene.h"
#include "n64/scene/sceneallocation.h"
#include "n64/scene/visiblescene.h"
#include "n64/track/portal.h"
#include "n64/weapon/weaponcontroller.h"
#include "n64/weapon/weaponmount.h"
#include "n64/weapon/weaponrender.h"
#include "n64/weapon/weaponrender_types.h"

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

/*
 * @ghidraAddress USA: 0x800c93a4
 * Weapon identifiers, controller layouts, and phase constants remain unfinished.
 */
void RenderRacerWeaponController(WeaponRenderCameraCandidate *camera,
                                 RenderableSceneObjectCandidate *object,
                                 s32 bufferIndex) {
    RacerWeaponControllerCandidate *controller = (RacerWeaponControllerCandidate *)object;
    RacerState *racer = controller->racer;
    Gfx *cursor;
    Gfx *effectCursor;
    WeaponMountConfiguration *configuration;
    f32 rotation[4][4];
    f32 orientation[4][4];
    f32 localMatrix[4][4];
    f32 worldMatrix[4][4];
    Mtx reflectionMatrix;
    f32 delta[3];
    f32 referenceOrigin[3];
    f32 origin[3];
    f32 transformed[3];
    f32 sideSigns[5] = {0, -1, -1, 1, 1};
    f32 glowPositions[5][3];
    f32 localGlowOffsets[5][3] = {
        {0, 0, 10}, {-8.5f, 0, 10}, {-22, 0, 10}, {8.5f, 0, 10}, {22, 0, 10}};
    Gfx *burstModels[5] = {g_adWeaponBurstFirstModel,
                           g_adWeaponBurstSecondModel,
                           g_adWeaponBurstThirdModel,
                           g_adWeaponBurstFourthModel,
                           g_adWeaponBurstFifthModel};
    u8 burstColors[4][4] = {{255, 0, 155, 0}, {232, 0, 255, 0}, {0, 120, 255, 0}, {107, 0, 255, 0}};
    f32 glowScale;
    f32 lateralOffset;
    f32 positiveOffset;
    f32 negativeOffset;
    f32 rowAngle;
    f64 step;
    s32 culled;
    s32 alpha;
    s32 i;
    u8 green;
    u8 blue;
    u8 red;
    s32 textureFrame;
    s32 tableIndex;

    object->displayListStart = g_pAlternateDisplayListCursor;
    lateralOffset = camera->farClipDistance + 500;
    delta[0] = camera->view.eyePosition[0] - racer->chassisEndpoints[1][0];
    delta[1] = camera->view.eyePosition[1] - racer->chassisEndpoints[1][1];
    delta[2] = camera->view.eyePosition[2] - racer->chassisEndpoints[1][2];
    culled = 0;
    if (delta[0] > lateralOffset || delta[0] < -lateralOffset) {
        culled = 1;
    }
    if (delta[1] > lateralOffset || delta[1] < -lateralOffset) {
        culled = 1;
    }
    if (delta[2] > lateralOffset || delta[2] < -lateralOffset) {
        culled = 1;
    }
    if (!culled && controller->phase != 0) {
        s32 weaponType;
        f32 aimX;
        f32 aimY;
        f32 aimZ;

        InterpolateTrackAmbientColorAtPosition(&controller->lighting,
                                               controller->renderable.position[0],
                                               controller->renderable.position[1],
                                               controller->renderable.position[2],
                                               0);
        SelectStrongestLocalPointLights(&controller->lighting,
                                        controller->renderable.position[0],
                                        controller->renderable.position[1],
                                        controller->renderable.position[2]);
        cursor = CalculateWeaponAttachmentDisplacement(&controller->renderable.scene);
        aimX = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
        aimY = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
        aimZ = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
        gSPSetLights7(cursor++, controller->lighting.lightSets[bufferIndex]);
        weaponType = controller->weaponType;
        configuration = controller->mountConfiguration;
        switch (weaponType) {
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
        case 21: {
            controller->renderable.position[0] += racer->position[0];
            controller->renderable.position[1] += racer->position[1];
            controller->renderable.position[2] += racer->position[2];
            BuildDirectionUpOrientationMatrixF(orientation,
                                               aimX,
                                               aimY,
                                               aimZ,
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            CopyMatrixWithAddedTranslation(
                orientation,
                controller->matrices[0],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            gDPSetCombineLERP(cursor++,
                              SHADE,
                              0,
                              TEXEL0,
                              0,
                              TEXEL0,
                              0,
                              PRIMITIVE,
                              0,
                              0,
                              0,
                              0,
                              COMBINED,
                              0,
                              0,
                              0,
                              COMBINED);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase != 1 && controller->phase != 5) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | CVG_X_ALPHA | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponArticulatedBody);
            if (controller->phase != 3 || controller->updateHingeMatrices != 0) {
                BuildZRotationMatrixDegrees(rotation, controller->baseHingeAngle);
                CopyMatrixWithAddedTranslation(
                    rotation, controller->matrices[1], -20.624374f, -0.000091f, -0.000164f);
                BuildZRotationMatrixDegrees(localMatrix, controller->tipHingeAngle);
                CopyMatrixWithAddedTranslation(
                    localMatrix, orientation, -18.692623138427734f, 1.568145f, -0.235715f);
                MultiplyMatrices4x4AliasSafe(orientation, rotation, orientation);
                CopyMatrixWithAddedTranslation(
                    orientation, controller->matrices[2], -20.624374f, -0.000091f, -0.000164f);
                BuildZRotationMatrixDegrees(rotation, -controller->baseHingeAngle);
                CopyMatrixWithAddedTranslation(
                    rotation, controller->matrices[3], 20.624376f, -0.000091f, -0.000164f);
                BuildZRotationMatrixDegrees(localMatrix, -controller->tipHingeAngle);
                CopyMatrixWithAddedTranslation(
                    localMatrix, orientation, 18.158544540405273f, 1.568145f, -0.235715f);
                MultiplyMatrices4x4AliasSafe(orientation, rotation, orientation);
                CopyMatrixWithAddedTranslation(
                    orientation, controller->matrices[4], 20.624376f, -0.000091f, -0.000164f);
                if ((f64)controller->tipHingeAngle >= 30.0) {
                    controller->updateHingeMatrices = 0;
                }
            }
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponNegativeBase);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[2], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponNegativeTip);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[3], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponPositiveBase);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[4], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponPositiveTip);
            origin[0] = 0;
            origin[1] = 0;
            origin[2] = 0;
            TransformPointByAffineMatrix(controller->matrices[0], origin, referenceOrigin);
            BuildYRotationMatrixDegrees(orientation, configuration->yawDegrees);
            for (i = 0; i < 5; ++i) {
                if ((controller->activeMountMask >> i) & 1) {
                    CopyMatrixWithAddedTranslation(orientation,
                                                   localMatrix,
                                                   configuration->position[0] * sideSigns[i],
                                                   configuration->position[1],
                                                   configuration->position[2]);
                    if (i != 0) {
                        MultiplyMatrices4x4AliasSafe(
                            localMatrix, controller->matrices[i], localMatrix);
                    }
                    MultiplyMatrices4x4AliasSafe(localMatrix, controller->matrices[0], worldMatrix);
                    TransformPointByAffineMatrix(worldMatrix, origin, transformed);
                    racer->weaponMountPositions[i][0] =
                        transformed[0] - referenceOrigin[0] + controller->renderable.position[0];
                    racer->weaponMountPositions[i][1] =
                        transformed[1] - referenceOrigin[1] + controller->renderable.position[1];
                    racer->weaponMountPositions[i][2] =
                        transformed[2] - referenceOrigin[2] + controller->renderable.position[2];
                    PackFloatMatrixToRspFixed(
                        worldMatrix, &(g_pSceneMatrixBuffer)[g_nSceneMatrixCount][bufferIndex]);
                    gSPMatrix(cursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPDisplayList(cursor++, configuration->displayList);
                }
                if ((i & 1) == 0) {
                    delta[0] = localGlowOffsets[i][0];
                    delta[1] = localGlowOffsets[i][1];
                    delta[2] = localGlowOffsets[i][2];
                    if (i != 0) {
                        MultiplyMatrices4x4AliasSafe(
                            controller->matrices[i], controller->matrices[0], rotation);
                        TransformPointByAffineMatrix(rotation, delta, transformed);
                    } else {
                        TransformPointByAffineMatrix(controller->matrices[0], delta, transformed);
                    }
                    glowPositions[i][0] =
                        transformed[0] - referenceOrigin[0] + controller->renderable.position[0];
                    glowPositions[i][1] =
                        transformed[1] - referenceOrigin[1] + controller->renderable.position[1];
                    glowPositions[i][2] =
                        transformed[2] - referenceOrigin[2] + controller->renderable.position[2];
                }
            }
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            glowScale = (s16)GenerateBoundedGameRandom(3);
            glowScale = (f32)((f64)glowScale * 0.1);
            glowScale = (f32)((f64)glowScale + 1.0);
            BuildScaleMatrix4x4(orientation, glowScale, glowScale, 0);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                glowPositions[0][0] - camera->view.eyePosition[0],
                glowPositions[0][1] - camera->view.eyePosition[1],
                glowPositions[0][2] - camera->view.eyePosition[2]);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, rotation);
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            CopyMatrixWithAddedTranslation(rotation,
                                           worldMatrix,
                                           glowPositions[0][0] - camera->view.eyePosition[0],
                                           glowPositions[0][1] - camera->view.eyePosition[1],
                                           glowPositions[0][2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(worldMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(effectCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPSetPrimColor(
                effectCursor++, 0, 0, 0, (s16)GenerateBoundedGameRandom(128) + 128, 0, 255);
            gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            CopyMatrixWithAddedTranslation(rotation,
                                           worldMatrix,
                                           glowPositions[2][0] - camera->view.eyePosition[0],
                                           glowPositions[2][1] - camera->view.eyePosition[1],
                                           glowPositions[2][2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(worldMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(effectCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPSetPrimColor(effectCursor++,
                            0,
                            0,
                            0,
                            (s16)GenerateBoundedGameRandom(64) + 64,
                            (s16)GenerateBoundedGameRandom(128) + 128,
                            255);
            gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            CopyMatrixWithAddedTranslation(rotation,
                                           worldMatrix,
                                           glowPositions[4][0] - camera->view.eyePosition[0],
                                           glowPositions[4][1] - camera->view.eyePosition[1],
                                           glowPositions[4][2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(worldMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(effectCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPSetPrimColor(effectCursor++,
                            0,
                            0,
                            0,
                            (s16)GenerateBoundedGameRandom(64) + 64,
                            (s16)GenerateBoundedGameRandom(128) + 128,
                            255);
            gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        }
        case 0:
        case 30: {
            f32 scale;

            controller->renderable.position[0] += racer->chassisEndpoints[1][0];
            controller->renderable.position[1] += racer->chassisEndpoints[1][1];
            controller->renderable.position[2] += racer->chassisEndpoints[1][2];
            scale = 0.5f;
            BuildScaleMatrix4x4(rotation, scale, scale, scale);
            CopyMatrixWithAddedTranslation(
                rotation,
                localMatrix,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            BuildDirectionUpOrientationMatrixF(rotation,
                                               aimX,
                                               aimY,
                                               aimZ,
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            MultiplyMatrices4x4AliasSafe(rotation, localMatrix, controller->matrices[0]);
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            gDPSetCombineLERP(cursor++,
                              SHADE,
                              0,
                              TEXEL0,
                              0,
                              TEXEL0,
                              0,
                              PRIMITIVE,
                              0,
                              0,
                              0,
                              0,
                              COMBINED,
                              0,
                              0,
                              0,
                              COMBINED);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase == 2 || controller->phase == 3) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponRadialBody);
            BuildYRotationMatrixDegrees(controller->matrices[1], controller->baseHingeAngle);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRadialBase);
            BuildXRotationMatrixDegrees(localMatrix, controller->tipHingeAngle);
            CopyMatrixWithAddedTranslation(
                localMatrix,
                orientation,
                -0.000011f,
                (f32)((f64)controller->attachmentVerticalOffset + (-56.421227)),
                (-43.88736f));
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[1], controller->matrices[2]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[2], controller->matrices[0], worldMatrix);
            PackFloatMatrixToRspFixed(worldMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRadialArm);
            BuildYRotationMatrixDegrees(worldMatrix, 120);
            MultiplyMatrices4x4AliasSafe(orientation, worldMatrix, localMatrix);
            MultiplyMatrices4x4AliasSafe(
                localMatrix, controller->matrices[1], controller->matrices[3]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[3], controller->matrices[0], worldMatrix);
            PackFloatMatrixToRspFixed(worldMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRadialArm);
            BuildYRotationMatrixDegrees(worldMatrix, 240);
            MultiplyMatrices4x4AliasSafe(orientation, worldMatrix, localMatrix);
            MultiplyMatrices4x4AliasSafe(
                localMatrix, controller->matrices[1], controller->matrices[4]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[4], controller->matrices[0], worldMatrix);
            PackFloatMatrixToRspFixed(worldMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRadialArm);
            origin[0] = 0;
            origin[1] = 0;
            origin[2] = 0;
            TransformPointByAffineMatrix(controller->matrices[0], origin, referenceOrigin);
            alpha = 0;
            if (controller->phase != 4 && controller->phase != 5) {
                BuildTranslationMatrixF(orientation,
                                        configuration->position[0],
                                        configuration->position[1],
                                        configuration->position[2]);
                MultiplyMatrices4x4AliasSafe(orientation, controller->matrices[1], orientation);
                MultiplyMatrices4x4AliasSafe(orientation, controller->matrices[0], worldMatrix);
                PackFloatMatrixToRspFixed(worldMatrix,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(cursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                switch (controller->weaponType) {
                case 0:
                    gSPDisplayList(cursor++, g_adWeaponDefaultAttachment);
                    gSPDisplayList(cursor++, g_adWeaponDefaultAttachmentDetail);
                    break;
                case 30:
                    delta[0] = 0;
                    delta[1] = (-70.0f);
                    delta[2] = 0;
                    TransformPointByAffineMatrix(controller->matrices[0], delta, transformed);
                    glowPositions[1][0] =
                        transformed[0] - referenceOrigin[0] + controller->renderable.position[0];
                    glowPositions[1][1] =
                        transformed[1] - referenceOrigin[1] + controller->renderable.position[1];
                    glowPositions[1][2] =
                        transformed[2] - referenceOrigin[2] + controller->renderable.position[2];
                    gSPDisplayList(cursor++, g_adWeaponReflectionSetup);
                    alpha = 1;
                    gDPSetTileSize(
                        cursor++, G_TX_RENDERTILE, 0, (u32)controller->baseHingeAngle, 0, 0);
                    guLookAtReflect(&reflectionMatrix,
                                    &controller->reflections[bufferIndex],
                                    racer->weaponAimDirection[0],
                                    racer->weaponAimDirection[1],
                                    racer->weaponAimDirection[2],
                                    0,
                                    0,
                                    0,
                                    racer->upVector[0],
                                    racer->upVector[1],
                                    racer->upVector[2]);
                    gSPLookAt(cursor++, &controller->reflections[bufferIndex]);
                    gSPDisplayList(cursor++, g_adWeaponReflectiveAttachment);
                    gSPClearGeometryMode(cursor++, G_TEXTURE_GEN);
                    break;
                }
            }
            delta[0] = 0;
            delta[1] = (-15.0f);
            delta[2] = 35.0f;
            TransformPointByAffineMatrix(controller->matrices[0], delta, transformed);
            glowPositions[0][0] =
                transformed[0] - referenceOrigin[0] + controller->renderable.position[0];
            glowPositions[0][1] =
                transformed[1] - referenceOrigin[1] + controller->renderable.position[1];
            glowPositions[0][2] =
                transformed[2] - referenceOrigin[2] + controller->renderable.position[2];
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            glowScale = (s16)GenerateBoundedGameRandom(3);
            glowScale = (f32)((f64)glowScale * 0.1);
            glowScale = (f32)((f64)glowScale + 1.0);
            BuildScaleMatrix4x4(orientation, glowScale, glowScale, 0);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                glowPositions[0][0] - camera->view.eyePosition[0],
                glowPositions[0][1] - camera->view.eyePosition[1],
                glowPositions[0][2] - camera->view.eyePosition[2]);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, orientation);
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            CopyMatrixWithAddedTranslation(orientation,
                                           worldMatrix,
                                           glowPositions[0][0] - camera->view.eyePosition[0],
                                           glowPositions[0][1] - camera->view.eyePosition[1],
                                           glowPositions[0][2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(worldMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(effectCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPSetPrimColor(
                effectCursor++, 0, 0, 0, (s16)GenerateBoundedGameRandom(128) + 128, 0, 255);
            gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            if (controller->weaponType == 30 && alpha) {
                gDPSetCombineLERP(effectCursor++,
                                  0,
                                  0,
                                  0,
                                  PRIMITIVE,
                                  PRIMITIVE,
                                  0,
                                  TEXEL0,
                                  0,
                                  0,
                                  0,
                                  0,
                                  COMBINED,
                                  0,
                                  0,
                                  0,
                                  COMBINED);
                gDPLoadTextureTile_4b(effectCursor++,
                                      g_abWeaponFlareTexture,
                                      G_IM_FMT_I,
                                      64,
                                      64,
                                      0,
                                      0,
                                      63,
                                      63,
                                      0,
                                      G_TX_CLAMP,
                                      G_TX_CLAMP,
                                      6,
                                      6,
                                      0,
                                      0);
                glowPositions[1][0] -= racer->upVector[0] * 7.0f;
                glowPositions[1][1] -= racer->upVector[1] * 7.0f;
                glowPositions[1][2] -= racer->upVector[2] * 7.0f;
                aimX = glowPositions[1][0] - camera->view.eyePosition[0];
                aimY = glowPositions[1][1] - camera->view.eyePosition[1];
                aimZ = glowPositions[1][2] - camera->view.eyePosition[2];
                NormalizeVectorComponentsOrZero(&aimX, &aimY, &aimZ);
                aimX *= (-70.0f);
                aimY *= (-70.0f);
                aimZ *= (-70.0f);
                BuildScaleMatrix4x4(orientation, 1.15f, 1.15f, 1);
                BuildZRotationMatrixDegrees(localMatrix, (s16)GenerateBoundedGameRandom(45));
                MultiplyMatrices4x4AliasSafe(orientation, localMatrix, orientation);
                MultiplyMatrices4x4AliasSafe(orientation, rotation, orientation);
                CopyMatrixWithAddedTranslation(
                    orientation,
                    worldMatrix,
                    glowPositions[1][0] - camera->view.eyePosition[0] + aimX,
                    glowPositions[1][1] - camera->view.eyePosition[1] + aimY,
                    glowPositions[1][2] - camera->view.eyePosition[2] + aimZ);
                PackFloatMatrixToRspFixed(worldMatrix,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gDPSetPrimColor(effectCursor++, 0, 0, 255, 255, 255, 255);
                gSPDisplayList(effectCursor++, g_adWeaponFlareQuad);
            }
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        }
        case 4: {
            controller->renderable.position[0] += racer->position[0];
            controller->renderable.position[1] += racer->position[1];
            controller->renderable.position[2] += racer->position[2];
            delta[0] = racer->gravity.acceleration[0];
            delta[1] = racer->gravity.acceleration[1];
            delta[2] = racer->gravity.acceleration[2];
            NormalizeVectorComponentsUnchecked(&delta[0], &delta[1], &delta[2]);
            lateralOffset = (f32)((f64)DotProduct3(delta, racer->lateralDirection) * 10.0);
            BuildScaleMatrix4x4(rotation, 0.6f, 0.6f, 0.6f);
            BuildClockwiseEulerZYXRotationMatrix(
                orientation, controller->baseHingeAngle, 0, controller->tipHingeAngle);
            BuildZRotationMatrixDegrees(worldMatrix, controller->tipHingeAngle);
            MultiplyMatrices4x4AliasSafe(rotation, orientation, orientation);
            MultiplyMatrices4x4AliasSafe(rotation, worldMatrix, worldMatrix);
            positiveOffset = (f32)((f64)lateralOffset + (-40.0));
            CopyMatrixWithAddedTranslation(orientation, rotation, positiveOffset, 0, 0);
            CopyMatrixWithAddedTranslation(
                worldMatrix, controller->matrices[3], positiveOffset, 0, 0);
            negativeOffset = (f32)((-40.0) - (f64)lateralOffset);
            CopyMatrixWithAddedTranslation(orientation, localMatrix, negativeOffset, 0, 0);
            CopyMatrixWithAddedTranslation(
                worldMatrix, controller->matrices[4], negativeOffset, 0, 0);
            BuildYRotationMatrixDegrees(worldMatrix, 180);
            MultiplyMatrices4x4AliasSafe(localMatrix, worldMatrix, localMatrix);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[4], worldMatrix, controller->matrices[4]);
            BuildDirectionUpOrientationMatrixF(controller->matrices[2],
                                               aimX,
                                               aimY,
                                               aimZ,
                                               -racer->gravity.acceleration[0],
                                               -racer->gravity.acceleration[1],
                                               -racer->gravity.acceleration[2]);
            MultiplyMatrices4x4AliasSafe(localMatrix, controller->matrices[2], localMatrix);
            MultiplyMatrices4x4AliasSafe(rotation, controller->matrices[2], orientation);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[3], controller->matrices[2], controller->matrices[3]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[4], controller->matrices[2], controller->matrices[4]);
            CopyMatrixWithAddedTranslation(
                orientation,
                controller->matrices[0],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            CopyMatrixWithAddedTranslation(
                localMatrix,
                controller->matrices[1],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[3],
                controller->matrices[3],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[4],
                controller->matrices[4],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            gDPSetCombineLERP(cursor++,
                              SHADE,
                              0,
                              TEXEL0,
                              0,
                              TEXEL0,
                              0,
                              PRIMITIVE,
                              0,
                              0,
                              0,
                              0,
                              COMBINED,
                              0,
                              0,
                              0,
                              COMBINED);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase != 1 && controller->phase != 5) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponTwinBody);
            PackFloatMatrixToRspFixed(controller->matrices[1],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponTwinBody);
            alpha = 1;
            switch (controller->phase) {
            case 2:
                alpha = GenerateBoundedGameRandom(2) & 1;
                /* Fall through. */
            case 3:
                if (controller->phase != 2) {
                    alpha = (s16)GenerateBoundedGameRandom(8) ? alpha : 0;
                }
                if (!alpha) {
                    break;
                }
                effectCursor = controller->phase != 1 && controller->phase != 5 ?
                                   g_pAlternateDisplayListCursor :
                                   cursor;
                gSPDisplayList(effectCursor++, g_adWeaponTwinBeamSetup);
                gDPSetPrimColor(effectCursor++, 0, 0, 255, 255, 255, 255);
                gDPSetTileSize(
                    effectCursor++, G_TX_RENDERTILE, 0, GenerateBoundedGameRandom(256), 0, 0);
                PackFloatMatrixToRspFixed(controller->matrices[0],
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(effectCursor++, g_adWeaponTwinBeam);
                PackFloatMatrixToRspFixed(controller->matrices[1],
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(effectCursor++, g_adWeaponTwinBeam);
                if (controller->phase == 3) {
                    gDPLoadTextureTile_4b(effectCursor++,
                                          g_abWeaponFlareTexture,
                                          G_IM_FMT_I,
                                          64,
                                          64,
                                          0,
                                          0,
                                          63,
                                          63,
                                          0,
                                          G_TX_CLAMP,
                                          G_TX_CLAMP,
                                          6,
                                          6,
                                          0,
                                          0);
                    gDPSetCombineLERP(effectCursor++,
                                      0,
                                      0,
                                      0,
                                      PRIMITIVE,
                                      PRIMITIVE,
                                      0,
                                      TEXEL0,
                                      0,
                                      0,
                                      0,
                                      0,
                                      COMBINED,
                                      0,
                                      0,
                                      0,
                                      COMBINED);
                    origin[0] = 0;
                    origin[1] = 0;
                    origin[2] = 0;
                    TransformPointByAffineMatrix(controller->matrices[0], origin, referenceOrigin);
                    delta[0] = (f32)((f64)lateralOffset + (-100.0));
                    delta[1] = 0;
                    delta[2] = 0;
                    TransformPointByAffineMatrix(controller->matrices[0], delta, transformed);
                    glowPositions[0][0] =
                        transformed[0] - referenceOrigin[0] + controller->renderable.position[0];
                    glowPositions[0][1] =
                        transformed[1] - referenceOrigin[1] + controller->renderable.position[1];
                    glowPositions[0][2] =
                        transformed[2] - referenceOrigin[2] + controller->renderable.position[2];
                    delta[0] = (f32)((f64)lateralOffset + 100.0);
                    delta[1] = 0;
                    delta[2] = 0;
                    TransformPointByAffineMatrix(controller->matrices[0], delta, transformed);
                    glowPositions[1][0] =
                        transformed[0] - referenceOrigin[0] + controller->renderable.position[0];
                    glowPositions[1][1] =
                        transformed[1] - referenceOrigin[1] + controller->renderable.position[1];
                    glowPositions[1][2] =
                        transformed[2] - referenceOrigin[2] + controller->renderable.position[2];
                    BuildDirectionUpOrientationMatrixF(
                        rotation,
                        camera->view.eyePosition[0] - camera->view.targetPosition[0],
                        camera->view.eyePosition[1] - camera->view.targetPosition[1],
                        camera->view.eyePosition[2] - camera->view.targetPosition[2],
                        camera->view.upVector[0],
                        camera->view.upVector[1],
                        camera->view.upVector[2]);
                    glowScale = controller->baseHingeAngle;
                    if ((f64)glowScale >= 180.0) {
                        glowScale = (f32)((f64)glowScale - 180.0);
                    }
                    if ((f64)glowScale >= 90.0) {
                        glowScale = (f32)(180.0 - (f64)glowScale);
                    }
                    glowScale = (f32)((f64)glowScale * 0.008333333333333333);
                    glowScale = (f32)(0.75 - (f64)glowScale);
                    glowScale = (f32)((f64)glowScale + 1.0);
                    BuildScaleMatrix4x4(orientation, 0.5f, (f32)((f64)glowScale * 0.5), 1);
                    MultiplyMatrices4x4AliasSafe(orientation, rotation, orientation);
                    gDPSetPrimColor(effectCursor++, 0, 0, 255, 255, 255, 80);
                    CopyMatrixWithAddedTranslation(
                        orientation,
                        worldMatrix,
                        glowPositions[0][0] - camera->view.eyePosition[0],
                        glowPositions[0][1] - camera->view.eyePosition[1],
                        glowPositions[0][2] - camera->view.eyePosition[2]);
                    PackFloatMatrixToRspFixed(
                        worldMatrix, &(g_pSceneMatrixBuffer)[g_nSceneMatrixCount][bufferIndex]);
                    gSPMatrix(effectCursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPDisplayList(effectCursor++, g_adWeaponFlareQuad);
                    CopyMatrixWithAddedTranslation(
                        orientation,
                        worldMatrix,
                        glowPositions[1][0] - camera->view.eyePosition[0],
                        glowPositions[1][1] - camera->view.eyePosition[1],
                        glowPositions[1][2] - camera->view.eyePosition[2]);
                    PackFloatMatrixToRspFixed(
                        worldMatrix, &(g_pSceneMatrixBuffer)[g_nSceneMatrixCount][bufferIndex]);
                    gSPMatrix(effectCursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPDisplayList(effectCursor++, g_adWeaponFlareQuad);
                }
                if (controller->phase != 1 && controller->phase != 5) {
                    g_pAlternateDisplayListCursor = effectCursor;
                } else {
                    cursor = effectCursor;
                }
                break;
            case 6: {
                f32 burstScale;

                gDPSetCombineLERP(g_pAlternateDisplayListCursor++,
                                  ENVIRONMENT,
                                  PRIMITIVE,
                                  TEXEL1,
                                  PRIMITIVE,
                                  0,
                                  0,
                                  0,
                                  TEXEL0,
                                  0,
                                  0,
                                  0,
                                  COMBINED,
                                  0,
                                  0,
                                  0,
                                  COMBINED);
                gDPSetEnvColor(g_pAlternateDisplayListCursor++, 255, 255, 255, 255);
                gSPTexture(
                    g_pAlternateDisplayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
                gDPSetRenderMode(g_pAlternateDisplayListCursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_XLU |
                                     FORCE_BL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
                gDPSetTextureLUT(g_pAlternateDisplayListCursor++, G_TT_NONE);
                gSPClearGeometryMode(g_pAlternateDisplayListCursor++, G_LIGHTING | G_CULL_BACK);
                burstScale = 1.0f;
                BuildScaleMatrix4x4(
                    rotation, controller->effect.beam.lengthScale[0], burstScale, burstScale);
                BuildScaleMatrix4x4(
                    orientation, controller->effect.beam.lengthScale[1], burstScale, burstScale);
                for (i = 0; i < 5; ++i) {
                    tableIndex = (s16)GenerateBoundedGameRandom(4);
                    gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                                    0,
                                    0,
                                    burstColors[tableIndex][0],
                                    burstColors[tableIndex][1],
                                    burstColors[tableIndex][2],
                                    (s16)GenerateBoundedGameRandom(4) * 64 + 64);
                    BuildXRotationMatrixDegrees(localMatrix, (s16)GenerateBoundedGameRandom(360));
                    MultiplyMatrices4x4AliasSafe(rotation, localMatrix, worldMatrix);
                    MultiplyMatrices4x4AliasSafe(orientation, localMatrix, localMatrix);
                    MultiplyMatrices4x4AliasSafe(worldMatrix, controller->matrices[3], worldMatrix);
                    PackFloatMatrixToRspFixed(
                        worldMatrix, &(g_pSceneMatrixBuffer)[g_nSceneMatrixCount][bufferIndex]);
                    gSPMatrix(g_pAlternateDisplayListCursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPDisplayList(g_pAlternateDisplayListCursor++, burstModels[i]);
                    MultiplyMatrices4x4AliasSafe(localMatrix, controller->matrices[4], worldMatrix);
                    PackFloatMatrixToRspFixed(
                        worldMatrix, &(g_pSceneMatrixBuffer)[g_nSceneMatrixCount][bufferIndex]);
                    gSPMatrix(g_pAlternateDisplayListCursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPDisplayList(g_pAlternateDisplayListCursor++, burstModels[i]);
                }
                if ((f64)controller->effect.beam.impactFlashState[0] == 1.0 ||
                    (f64)controller->effect.beam.impactFlashState[1] == 1.0) {
                    s32 impactFrame;

                    impactFrame = (s16)GenerateBoundedGameRandom(5);
                    gDPLoadTextureBlock(g_pAlternateDisplayListCursor++,
                                        g_abWeaponImpactColorFrames[impactFrame],
                                        G_IM_FMT_RGBA,
                                        G_IM_SIZ_16b,
                                        32,
                                        32,
                                        0,
                                        G_TX_WRAP,
                                        G_TX_WRAP,
                                        5,
                                        5,
                                        0,
                                        0);
                    gDPSetTextureImage(g_pAlternateDisplayListCursor++,
                                       G_IM_FMT_I,
                                       G_IM_SIZ_16b,
                                       1,
                                       g_abWeaponImpactAlphaFrames[impactFrame]);
                    gDPSetTile(g_pAlternateDisplayListCursor++,
                               G_IM_FMT_I,
                               G_IM_SIZ_16b,
                               0,
                               256,
                               G_TX_LOADTILE,
                               0,
                               G_TX_WRAP,
                               5,
                               0,
                               G_TX_WRAP,
                               5,
                               0);
                    gDPLoadSync(g_pAlternateDisplayListCursor++);
                    gDPLoadBlock(g_pAlternateDisplayListCursor++,
                                 G_TX_LOADTILE,
                                 0,
                                 0,
                                 32 * 32 / 4 - 1,
                                 (1U << G_TX_DXT_FRAC) / (32 / 16));
                    gDPPipeSync(g_pAlternateDisplayListCursor++);
                    gDPSetTile(g_pAlternateDisplayListCursor++,
                               G_IM_FMT_I,
                               G_IM_SIZ_4b,
                               32 / 2 / 8,
                               256,
                               1,
                               0,
                               G_TX_WRAP,
                               5,
                               0,
                               G_TX_WRAP,
                               5,
                               0);
                    gDPSetTileSize(g_pAlternateDisplayListCursor++,
                                   1,
                                   0,
                                   0,
                                   31 << G_TEXTURE_IMAGE_FRAC,
                                   31 << G_TEXTURE_IMAGE_FRAC);
                    gDPSetCombineLERP(g_pAlternateDisplayListCursor++,
                                      0,
                                      0,
                                      0,
                                      TEXEL0,
                                      0,
                                      0,
                                      0,
                                      TEXEL1,
                                      0,
                                      0,
                                      0,
                                      COMBINED,
                                      0,
                                      0,
                                      0,
                                      COMBINED);
                    gDPSetTextureLUT(g_pAlternateDisplayListCursor++, G_TT_NONE);
                    gSPTexture(
                        g_pAlternateDisplayListCursor++, 0x4000, 0x4000, 0, G_TX_RENDERTILE, G_ON);
                    BuildZRotationMatrixDegrees(rotation, (s16)GenerateBoundedGameRandom(360));
                    BuildDirectionUpOrientationMatrixF(
                        orientation,
                        camera->view.eyePosition[0] - camera->view.targetPosition[0],
                        camera->view.eyePosition[1] - camera->view.targetPosition[1],
                        camera->view.eyePosition[2] - camera->view.targetPosition[2],
                        camera->view.upVector[0],
                        camera->view.upVector[1],
                        camera->view.upVector[2]);
                    MultiplyMatrices4x4AliasSafe(rotation, orientation, rotation);
                    if ((f64)controller->effect.beam.impactFlashState[0] == 1.0) {
                        CopyMatrixWithAddedTranslation(rotation,
                                                       orientation,
                                                       controller->effect.beam.endPositions[0][0] -
                                                           camera->view.eyePosition[0],
                                                       controller->effect.beam.endPositions[0][1] -
                                                           camera->view.eyePosition[1],
                                                       controller->effect.beam.endPositions[0][2] -
                                                           camera->view.eyePosition[2]);
                        PackFloatMatrixToRspFixed(
                            orientation, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                        gSPMatrix(
                            g_pAlternateDisplayListCursor++,
                            &((Mtx(*)[2])g_pSceneMatrixBuffer)[g_nSceneMatrixCount++][bufferIndex],
                            G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                        gSPDisplayList(g_pAlternateDisplayListCursor++, g_adWeaponImpactQuad);
                    }
                    if ((f64)controller->effect.beam.impactFlashState[1] == 1.0) {
                        CopyMatrixWithAddedTranslation(rotation,
                                                       orientation,
                                                       controller->effect.beam.endPositions[1][0] -
                                                           camera->view.eyePosition[0],
                                                       controller->effect.beam.endPositions[1][1] -
                                                           camera->view.eyePosition[1],
                                                       controller->effect.beam.endPositions[1][2] -
                                                           camera->view.eyePosition[2]);
                        PackFloatMatrixToRspFixed(
                            orientation, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                        gSPMatrix(
                            g_pAlternateDisplayListCursor++,
                            &((Mtx(*)[2])g_pSceneMatrixBuffer)[g_nSceneMatrixCount++][bufferIndex],
                            G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                        gSPDisplayList(g_pAlternateDisplayListCursor++, g_adWeaponImpactQuad);
                    }
                }
                break;
            }
            }
            break;
        }
        case 22:
        case 23:
        case 24:
        case 25: {
            f32 scale;

            controller->renderable.position[0] += racer->chassisEndpoints[1][0];
            controller->renderable.position[1] += racer->chassisEndpoints[1][1];
            controller->renderable.position[2] += racer->chassisEndpoints[1][2];
            BuildDirectionUpOrientationMatrixF(rotation,
                                               aimX,
                                               aimY,
                                               aimZ,
                                               -racer->gravity.acceleration[0],
                                               -racer->gravity.acceleration[1],
                                               -racer->gravity.acceleration[2]);
            CopyMatrixWithAddedTranslation(
                rotation,
                controller->matrices[0],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            gDPSetCombineLERP(cursor++,
                              SHADE,
                              0,
                              TEXEL0,
                              0,
                              TEXEL0,
                              0,
                              PRIMITIVE,
                              0,
                              0,
                              0,
                              0,
                              COMBINED,
                              0,
                              0,
                              0,
                              COMBINED);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase != 1 && controller->phase != 5) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | CVG_X_ALPHA | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            BuildTranslationMatrixF(orientation, 0, controller->effect.launcher.coverOffsets[0], 0);
            BuildXRotationMatrixDegrees(rotation, controller->baseHingeAngle);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, worldMatrix);
            CopyMatrixWithAddedTranslation(
                worldMatrix, localMatrix, -29.906414031982422f, -2.423224925994873f, (-0.251734f));
            MultiplyMatrices4x4AliasSafe(localMatrix, controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponLauncherLeftCover);
            BuildTranslationMatrixF(orientation, 0, controller->effect.launcher.coverOffsets[1], 0);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, worldMatrix);
            CopyMatrixWithAddedTranslation(
                worldMatrix, localMatrix, 29.521347045898438f, -2.4983439445495605f, (-0.247881f));
            MultiplyMatrices4x4AliasSafe(localMatrix, controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponLauncherRightCover);
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponLauncherBase);
            rowAngle = 0;
            for (i = 0, step = 25.0; i < 8; ++i) {
                if (controller->effect.launcher.slotStates[i] < 3) {
                    if (controller->effect.launcher.slotStates[i] == 2) {
                        if (i & 1) {
                            BuildTranslationMatrixF(
                                rotation, 0, 0, controller->effect.launcher.retractionOffsets[1]);
                            BuildYRotationMatrixDegrees(orientation, 20);
                        } else {
                            BuildTranslationMatrixF(
                                rotation, 0, 0, controller->effect.launcher.retractionOffsets[0]);
                            BuildYRotationMatrixDegrees(orientation, -20);
                        }
                    } else {
                        BuildTranslationMatrixF(rotation, 0, 0, 20);
                        if (i & 1) {
                            BuildYRotationMatrixDegrees(
                                orientation, controller->secondaryTipHingeAngle - rowAngle);
                        } else {
                            BuildYRotationMatrixDegrees(orientation,
                                                        controller->tipHingeAngle + rowAngle);
                        }
                    }
                    MultiplyMatrices4x4AliasSafe(rotation, orientation, orientation);
                    if (i & 1) {
                        CopyMatrixWithAddedTranslation(orientation,
                                                       localMatrix,
                                                       29.747344970703125f,
                                                       -2.4235079288482666f,
                                                       (-10.163477f));
                    } else {
                        CopyMatrixWithAddedTranslation(orientation,
                                                       localMatrix,
                                                       -30.272239685058594f,
                                                       -2.423506021499634f,
                                                       (-10.092245f));
                    }
                    MultiplyMatrices4x4AliasSafe(localMatrix, controller->matrices[0], orientation);
                    PackFloatMatrixToRspFixed(
                        orientation, &(g_pSceneMatrixBuffer)[g_nSceneMatrixCount][bufferIndex]);
                    gSPMatrix(cursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPDisplayList(cursor++, g_adWeaponLauncherSlot);
                }
                if (i & 1) {
                    rowAngle = (f32)((f64)rowAngle + step);
                }
            }
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponLauncherHousing);
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            aimX = racer->weaponAimDirection[0] * (-5.0f) - racer->gravity.acceleration[0] * 5.0f;
            aimY = racer->weaponAimDirection[1] * (-5.0f) - racer->gravity.acceleration[1] * 5.0f;
            aimZ = racer->weaponAimDirection[2] * (-5.0f) - racer->gravity.acceleration[2] * 5.0f;
            scale = 1.5f;
            BuildScaleMatrix4x4(rotation, scale, scale, 1);
            BuildDirectionUpOrientationMatrixF(
                orientation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            MultiplyMatrices4x4AliasSafe(rotation, orientation, orientation);
            CopyMatrixWithAddedTranslation(
                orientation,
                worldMatrix,
                controller->renderable.position[0] - camera->view.eyePosition[0] + aimX,
                controller->renderable.position[1] - camera->view.eyePosition[1] + aimY,
                controller->renderable.position[2] - camera->view.eyePosition[2] + aimZ);
            PackFloatMatrixToRspFixed(worldMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(effectCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPSetPrimColor(effectCursor++, 0, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, 255);
            gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            BuildXRotationMatrixDegrees(rotation, controller->baseHingeAngle);
            BuildYRotationMatrixDegrees(orientation, GenerateBoundedGameRandom(360));
            gDPLoadTextureTile_4b(effectCursor++,
                                  g_abWeaponLauncherCoverTexture,
                                  G_IM_FMT_I,
                                  32,
                                  32,
                                  0,
                                  0,
                                  32,
                                  32,
                                  0,
                                  G_TX_WRAP,
                                  G_TX_WRAP,
                                  5,
                                  5,
                                  0,
                                  0);
            if ((f64)controller->effect.launcher.coverOffsets[0] != 0) {
                gDPSetPrimColor(effectCursor++,
                                0,
                                0,
                                255,
                                255,
                                255,
                                (u32)(controller->effect.launcher.coverOffsets[0] * (-8.0f)));
                BuildScaleMatrix4x4(
                    worldMatrix,
                    1,
                    (f32)((f64)controller->effect.launcher.coverOffsets[0] * (-0.1)),
                    1);
                MultiplyMatrices4x4AliasSafe(worldMatrix, orientation, worldMatrix);
                CopyMatrixWithAddedTranslation(
                    worldMatrix,
                    localMatrix,
                    -30.051387786865234f,
                    (f32)((f64)controller->effect.launcher.coverOffsets[0] + 31.517955),
                    (-11.032542f));
                MultiplyMatrices4x4AliasSafe(localMatrix, rotation, localMatrix);
                MultiplyMatrices4x4AliasSafe(localMatrix, controller->matrices[0], worldMatrix);
                PackFloatMatrixToRspFixed(worldMatrix,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(effectCursor++, g_adWeaponLauncherCoverEffect);
                gSPDisplayList(effectCursor++, g_adWeaponLauncherCoverDetail);
            }
            if ((f64)controller->effect.launcher.coverOffsets[1] != 0) {
                gDPSetPrimColor(effectCursor++,
                                0,
                                0,
                                255,
                                255,
                                255,
                                (u32)(controller->effect.launcher.coverOffsets[1] * (-8.0f)));
                BuildScaleMatrix4x4(
                    worldMatrix,
                    1,
                    (f32)((f64)controller->effect.launcher.coverOffsets[1] * (-0.1)),
                    1);
                MultiplyMatrices4x4AliasSafe(worldMatrix, orientation, worldMatrix);
                CopyMatrixWithAddedTranslation(
                    worldMatrix,
                    localMatrix,
                    29.924842834472656f,
                    (f32)((f64)controller->effect.launcher.coverOffsets[1] + 31.305617),
                    (-10.710123f));
                MultiplyMatrices4x4AliasSafe(localMatrix, rotation, localMatrix);
                MultiplyMatrices4x4AliasSafe(localMatrix, controller->matrices[0], worldMatrix);
                PackFloatMatrixToRspFixed(worldMatrix,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(effectCursor++, g_adWeaponLauncherCoverEffect);
                gSPDisplayList(effectCursor++, g_adWeaponLauncherCoverDetail);
            }
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        }
        case 31:
        case 32: {
            f32 scale;

            controller->renderable.position[0] += racer->chassisEndpoints[1][0];
            controller->renderable.position[1] += racer->chassisEndpoints[1][1];
            controller->renderable.position[2] += racer->chassisEndpoints[1][2];
            BuildDirectionUpOrientationMatrixF(controller->matrices[0],
                                               aimX,
                                               aimY,
                                               aimZ,
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[0],
                controller->matrices[1],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[1],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            gDPSetCombineLERP(cursor++,
                              SHADE,
                              0,
                              TEXEL0,
                              0,
                              TEXEL0,
                              0,
                              PRIMITIVE,
                              0,
                              0,
                              0,
                              0,
                              COMBINED,
                              0,
                              0,
                              0,
                              COMBINED);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase == 2 || controller->phase == 3 || controller->phase == 4) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponRotatingBody);
            if (controller->phase != 4 && controller->phase != 5) {
                gSPDisplayList(cursor++, g_adWeaponRotatingReflectionSetup);
                guLookAtReflect(&reflectionMatrix,
                                &controller->reflections[bufferIndex],
                                racer->weaponAimDirection[0],
                                racer->weaponAimDirection[1],
                                racer->weaponAimDirection[2],
                                0,
                                0,
                                0,
                                racer->upVector[0],
                                racer->upVector[1],
                                racer->upVector[2]);
                gSPLookAt(cursor++, &controller->reflections[bufferIndex]);
                gDPSetTileSize(cursor++,
                               1,
                               (u32)(controller->baseHingeAngle + controller->baseHingeAngle),
                               0,
                               0,
                               0);
                BuildClockwiseEulerZYXRotationMatrix(
                    rotation, controller->secondaryTipHingeAngle, 0, controller->tipHingeAngle);
                MultiplyMatrices4x4AliasSafe(rotation, controller->matrices[1], orientation);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(cursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(cursor++, g_adWeaponRotatingSurface);
                if (controller->weaponType == 31) {
                    gSPDisplayList(cursor++, g_adWeaponRotatingDetail);
                }
                gSPClearGeometryMode(cursor++, G_TEXTURE_GEN);
            }
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            red = 255;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            BuildScaleMatrix4x4(orientation, 0.6f, 0.6f, 0.6f);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, rotation);
            referenceOrigin[2] = 10.0f;
            delta[2] = 10.0f;
            if (controller->weaponType == 31) {
                delta[0] = (-22.0f);
                delta[1] = 4.0f;
                referenceOrigin[0] = 22.0f;
                referenceOrigin[1] = 4.0f;
                TransformPointByAffineMatrix(controller->matrices[0], delta, transformed);
                CopyMatrixWithAddedTranslation(rotation,
                                               orientation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gDPSetPrimColor(effectCursor++, 0, 0, 255, 255, 0, 255);
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
                TransformPointByAffineMatrix(controller->matrices[0], referenceOrigin, transformed);
                scale = (-1.0f);
                green = 0;
                blue = 255;
                CopyMatrixWithAddedTranslation(rotation,
                                               orientation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gDPSetPrimColor(effectCursor++, 0, 0, 255, 255, 0, 255);
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            } else {
                scale = 4.0f;
                green = 255;
                blue = 0;
            }
            if (((s32)controller->baseHingeAngle & 63) >= 32) {
                delta[0] = (-22.0f);
            } else {
                delta[0] = 22.0f;
            }
            delta[1] = scale;
            TransformPointByAffineMatrix(controller->matrices[0], delta, transformed);
            CopyMatrixWithAddedTranslation(
                rotation,
                orientation,
                controller->renderable.position[0] - camera->view.eyePosition[0] + transformed[0],
                controller->renderable.position[1] - camera->view.eyePosition[1] + transformed[1],
                controller->renderable.position[2] - camera->view.eyePosition[2] + transformed[2]);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(effectCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPSetPrimColor(effectCursor++, 0, 0, red, green, blue, 255);
            gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        }
        case 1: {
            f32 scale;

            controller->renderable.position[0] += racer->chassisEndpoints[1][0];
            controller->renderable.position[1] += racer->chassisEndpoints[1][1];
            controller->renderable.position[2] += racer->chassisEndpoints[1][2];
            BuildScaleMatrix4x4(rotation, 0.6f, 0.6f, 0.6f);
            BuildDirectionUpOrientationMatrixF(orientation,
                                               aimX,
                                               aimY,
                                               aimZ,
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, controller->matrices[4]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[4],
                controller->matrices[0],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            gDPSetCombineLERP(cursor++,
                              SHADE,
                              0,
                              TEXEL0,
                              0,
                              TEXEL0,
                              0,
                              PRIMITIVE,
                              0,
                              0,
                              0,
                              0,
                              COMBINED,
                              0,
                              0,
                              0,
                              COMBINED);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase == 2 || controller->phase == 3 || controller->phase == 4) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponHingedBody);
            BuildYRotationMatrixDegrees(controller->matrices[3], controller->baseHingeAngle);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[3], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponHingedYawMount);
            BuildZRotationMatrixDegrees(rotation, controller->tipHingeAngle);
            CopyMatrixWithAddedTranslation(rotation,
                                           controller->matrices[1],
                                           15.713871002197266f,
                                           -7.668492794036865f,
                                           (-0.187359f));
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], controller->matrices[0], localMatrix);
            PackFloatMatrixToRspFixed(localMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponHingedBase);
            BuildYRotationMatrixDegrees(worldMatrix, 180);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], worldMatrix, controller->matrices[2]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[2], controller->matrices[0], rotation);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponHingedBase);
            BuildZRotationMatrixDegrees(rotation, controller->secondaryTipHingeAngle);
            CopyMatrixWithAddedTranslation(
                rotation, orientation, 14.690261840820312f, -0.09239199757575989f, 0);
            MultiplyMatrices4x4AliasSafe(orientation, controller->matrices[1], orientation);
            MultiplyMatrices4x4AliasSafe(orientation, controller->matrices[0], localMatrix);
            PackFloatMatrixToRspFixed(localMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponHingedTip);
            MultiplyMatrices4x4AliasSafe(orientation, worldMatrix, orientation);
            MultiplyMatrices4x4AliasSafe(orientation, controller->matrices[0], rotation);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponHingedTip);
            if (controller->phase != 4 && controller->phase != 5) {
                scale = 1.3f;
                BuildScaleMatrix4x4(localMatrix, scale, scale, scale);
                CopyMatrixWithAddedTranslation(localMatrix,
                                               rotation,
                                               -0.10035400092601776f,
                                               -39.640769958496094f,
                                               (-0.50307f));
                MultiplyMatrices4x4AliasSafe(rotation, controller->matrices[0], orientation);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(cursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(cursor++, g_adWeaponHingedAttachment);
                gSPDisplayList(cursor++, g_adWeaponHingedAttachmentDetail);
            }
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            BuildScaleMatrix4x4(orientation, 0.6f, 0.6f, 0.6f);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, rotation);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[3], controller->matrices[4], controller->matrices[3]);
            for (i = 0; i < WEAPON_HINGED_GLOW_POINT_COUNT; ++i) {
                TransformPointByAffineMatrix(
                    controller->matrices[g_adWeaponHingedGlowPoints[i].matrixIndex],
                    g_adWeaponHingedGlowPoints[i].position,
                    transformed);
                CopyMatrixWithAddedTranslation(rotation,
                                               orientation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gDPSetPrimColor(
                    effectCursor++, 0, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, 255);
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            }
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        }
        case 26: {
            f32 scale;

            controller->renderable.position[0] += racer->position[0];
            controller->renderable.position[1] += racer->position[1];
            controller->renderable.position[2] += racer->position[2];
            BuildDirectionUpOrientationMatrixF(controller->matrices[0],
                                               aimX,
                                               aimY,
                                               aimZ,
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[0],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase != 1 && controller->phase != 5) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponMovingGlowBody);
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            scale = 1.0f;
            BuildScaleMatrix4x4(orientation, scale, scale, scale);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, rotation);
            tableIndex = 0;
            for (i = 0; i < 3; ++i) {
                if (i == 2) {
                    tableIndex = (s32)((f32)tableIndex + controller->secondaryTipHingeAngle);
                }
                TransformPointByAffineMatrix(
                    controller->matrices[g_adWeaponMovingGlowPoints[tableIndex].matrixIndex],
                    g_adWeaponMovingGlowPoints[tableIndex].position,
                    transformed);
                CopyMatrixWithAddedTranslation(rotation,
                                               orientation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                if (i == 2) {
                    gDPSetPrimColor(effectCursor++,
                                    0,
                                    0,
                                    GenerateBoundedGameRandom(128) + 128,
                                    GenerateBoundedGameRandom(128) + 128,
                                    0,
                                    255);
                } else {
                    gDPSetPrimColor(
                        effectCursor++, 0, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, 255);
                }
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
                ++tableIndex;
            }
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        }
        case 27: {
            f32 scale;

            controller->renderable.position[0] += racer->position[0];
            controller->renderable.position[1] += racer->position[1];
            controller->renderable.position[2] += racer->position[2];
            BuildZRotationMatrixDegrees(rotation, controller->baseHingeAngle);
            BuildDirectionUpOrientationMatrixF(orientation,
                                               aimX,
                                               aimY,
                                               aimZ,
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            MultiplyMatrices4x4AliasSafe(rotation, orientation, controller->matrices[0]);
            BuildZRotationMatrixDegrees(rotation, -controller->baseHingeAngle);
            MultiplyMatrices4x4AliasSafe(rotation, orientation, controller->matrices[1]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[0],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase != 1 && controller->phase != 5) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponCounterRotatingFirstBody);
            CopyMatrixWithAddedTranslation(
                controller->matrices[1],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponCounterRotatingSecondBody);
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            scale = 1.0f;
            BuildScaleMatrix4x4(orientation, scale, scale, scale);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, rotation);
            tableIndex = 0;
            for (i = 0; i < 4; ++i) {
                if (i == 2) {
                    tableIndex = (s32)((f32)tableIndex + (controller->secondaryTipHingeAngle +
                                                          controller->secondaryTipHingeAngle));
                }
                TransformPointByAffineMatrix(
                    controller
                        ->matrices[g_adWeaponCounterRotatingGlowPoints[tableIndex].matrixIndex],
                    g_adWeaponCounterRotatingGlowPoints[tableIndex].position,
                    transformed);
                CopyMatrixWithAddedTranslation(rotation,
                                               orientation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                if (i < 2) {
                    gDPSetPrimColor(
                        effectCursor++, 0, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, 255);
                } else {
                    gDPSetPrimColor(effectCursor++,
                                    0,
                                    0,
                                    GenerateBoundedGameRandom(128) + 128,
                                    GenerateBoundedGameRandom(128) + 128,
                                    0,
                                    255);
                }
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
                ++tableIndex;
            }
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        }
        case 2:
            controller->renderable.position[0] += racer->chassisEndpoints[1][0];
            controller->renderable.position[1] += racer->chassisEndpoints[1][1];
            controller->renderable.position[2] += racer->chassisEndpoints[1][2];
            BuildDirectionUpOrientationMatrixF(rotation,
                                               aimX,
                                               aimY,
                                               aimZ,
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            CopyMatrixWithAddedTranslation(
                rotation,
                controller->matrices[0],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase == 2 || controller->phase == 3 || controller->phase == 10) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponSpinningBody);
            BuildZRotationMatrixDegrees(orientation, controller->baseHingeAngle);
            CopyMatrixWithAddedTranslation(orientation, localMatrix, 0, 0, 10.0f);
            MultiplyMatrices4x4AliasSafe(localMatrix, rotation, rotation);
            CopyMatrixWithAddedTranslation(
                rotation,
                orientation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponSpinningRotor);
            if (controller->phase == 3) {
                textureFrame = GenerateBoundedGameRandom(5);
                gDPSetTextureImage(cursor++,
                                   G_IM_FMT_RGBA,
                                   G_IM_SIZ_16b,
                                   1,
                                   g_abWeaponSpinningColorFrames[textureFrame]);
                gDPSetTile(cursor++,
                           G_IM_FMT_RGBA,
                           G_IM_SIZ_16b,
                           0,
                           0,
                           G_TX_LOADTILE,
                           0,
                           G_TX_WRAP,
                           5,
                           0,
                           G_TX_WRAP,
                           5,
                           0);
                gDPLoadSync(cursor++);
                gDPLoadBlock(cursor++,
                             G_TX_LOADTILE,
                             0,
                             0,
                             32 * 32 - 1,
                             (1U << G_TX_DXT_FRAC) / (32 * 2 / 8));
                gDPPipeSync(cursor++);
                gDPSetTile(cursor++,
                           G_IM_FMT_RGBA,
                           G_IM_SIZ_16b,
                           32 * 2 / 8,
                           0,
                           G_TX_RENDERTILE,
                           0,
                           G_TX_WRAP,
                           5,
                           0,
                           G_TX_WRAP,
                           5,
                           0);
                gDPSetTileSize(cursor++,
                               G_TX_RENDERTILE,
                               0,
                               0,
                               31 << G_TEXTURE_IMAGE_FRAC,
                               31 << G_TEXTURE_IMAGE_FRAC);
                gDPSetTextureImage(cursor++,
                                   G_IM_FMT_I,
                                   G_IM_SIZ_16b,
                                   1,
                                   g_abWeaponImpactAlphaFrames[textureFrame]);
                gDPSetTile(cursor++,
                           G_IM_FMT_I,
                           G_IM_SIZ_16b,
                           0,
                           256,
                           G_TX_LOADTILE,
                           0,
                           G_TX_WRAP,
                           5,
                           0,
                           G_TX_WRAP,
                           5,
                           0);
                gDPLoadSync(cursor++);
                gDPLoadBlock(cursor++,
                             G_TX_LOADTILE,
                             0,
                             0,
                             32 * 32 / 4 - 1,
                             (1U << G_TX_DXT_FRAC) / (32 / 16));
                gDPPipeSync(cursor++);
                gDPSetTile(cursor++,
                           G_IM_FMT_I,
                           G_IM_SIZ_4b,
                           32 / 2 / 8,
                           256,
                           1,
                           0,
                           G_TX_WRAP,
                           5,
                           0,
                           G_TX_WRAP,
                           5,
                           0);
                gDPSetTileSize(
                    cursor++, 1, 0, 0, 31 << G_TEXTURE_IMAGE_FRAC, 31 << G_TEXTURE_IMAGE_FRAC);
                gDPSetCombineLERP(cursor++,
                                  0,
                                  0,
                                  0,
                                  TEXEL0,
                                  0,
                                  0,
                                  0,
                                  TEXEL1,
                                  0,
                                  0,
                                  0,
                                  COMBINED,
                                  0,
                                  0,
                                  0,
                                  COMBINED);
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_XLU |
                                     FORCE_BL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
                gDPSetTextureLUT(cursor++, G_TT_NONE);
                gSPTexture(cursor++, 0x4000, 0x4000, 0, G_TX_RENDERTILE, G_ON);
                BuildZRotationMatrixDegrees(rotation, GenerateBoundedGameRandom(360));
                BuildDirectionUpOrientationMatrixF(
                    orientation,
                    camera->view.eyePosition[0] - camera->view.targetPosition[0],
                    camera->view.eyePosition[1] - camera->view.targetPosition[1],
                    camera->view.eyePosition[2] - camera->view.targetPosition[2],
                    camera->view.upVector[0],
                    camera->view.upVector[1],
                    camera->view.upVector[2]);
                MultiplyMatrices4x4AliasSafe(rotation, orientation, rotation);
                CopyMatrixWithAddedTranslation(
                    rotation,
                    orientation,
                    controller->renderable.position[0] - camera->view.eyePosition[0],
                    controller->renderable.position[1] - camera->view.eyePosition[1],
                    controller->renderable.position[2] - camera->view.eyePosition[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(cursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(cursor++, g_adWeaponSpinningFlashQuad);
            }
            break;
        case 33: {
            f32 scale;

            controller->renderable.position[0] += racer->position[0];
            controller->renderable.position[1] += racer->position[1];
            controller->renderable.position[2] += racer->position[2];
            BuildDirectionUpOrientationMatrixF(controller->matrices[1],
                                               aimX,
                                               aimY,
                                               aimZ,
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[1],
                controller->matrices[0],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            switch (controller->phase) {
            case 2:
            case 3:
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
                break;
            case 11:
                alpha = 255 - racer->transparency;
                break;
            default:
                alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
                break;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponFadingBody);
            BuildYRotationMatrixDegrees(orientation, controller->baseHingeAngle);
            MultiplyMatrices4x4AliasSafe(orientation, controller->matrices[0], rotation);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponFadingRotor);
            gSPDisplayList(cursor++, g_adWeaponFadingRotorDetail);
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            scale = 1.0f;
            BuildScaleMatrix4x4(orientation, scale, scale, scale);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, rotation);
            delta[0] = 0.09484f;
            delta[1] = 12.826251f;
            delta[2] = 8.59689f;
            TransformPointByAffineMatrix(controller->matrices[1], delta, transformed);
            CopyMatrixWithAddedTranslation(
                rotation,
                orientation,
                controller->renderable.position[0] - camera->view.eyePosition[0] + transformed[0],
                controller->renderable.position[1] - camera->view.eyePosition[1] + transformed[1],
                controller->renderable.position[2] - camera->view.eyePosition[2] + transformed[2]);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(effectCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            alpha = controller->phase == 11 ? 255 - racer->transparency : 255;
            gDPSetPrimColor(
                effectCursor++, 0, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, alpha);
            gDPPipeSync(effectCursor++);
            gSPVertex(effectCursor++, g_avWeaponFadingGlowVertices, 8, 0);
            gSP2Triangles(effectCursor++, 0, 1, 2, 0, 0, 2, 3, 0);
            alpha = controller->phase == 11 ? 255 - racer->transparency : 255;
            gDPSetPrimColor(effectCursor++, 0, 0, 255, 255, 255, alpha);
            gSP2Triangles(effectCursor++, 4, 5, 6, 0, 4, 6, 7, 0);
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        }
        case 3: {
            f32 scale;
            f32 basePivotX;
            f32 basePivotY;
            f32 basePivotZ;

            controller->renderable.position[0] += racer->chassisEndpoints[1][0];
            controller->renderable.position[1] += racer->chassisEndpoints[1][1];
            controller->renderable.position[2] += racer->chassisEndpoints[1][2];
            BuildYRotationMatrixDegrees(rotation, controller->secondaryTipHingeAngle);
            BuildDirectionUpOrientationMatrixF(orientation,
                                               aimX,
                                               aimY,
                                               aimZ,
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            MultiplyMatrices4x4AliasSafe(rotation, orientation, controller->matrices[3]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[3],
                controller->matrices[0],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            gDPSetCombineLERP(cursor++,
                              SHADE,
                              0,
                              TEXEL0,
                              0,
                              TEXEL0,
                              0,
                              PRIMITIVE,
                              0,
                              0,
                              0,
                              0,
                              COMBINED,
                              0,
                              0,
                              0,
                              COMBINED);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase != 1 && controller->phase != 5) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | CVG_X_ALPHA | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponRotatingBeamBody);
            if (controller->phase != 5 && (f64)controller->effect.rotatingBeam.elapsedFrames == 0) {
                BuildTranslationMatrixF(rotation, 0, controller->attachmentVerticalOffset, 0);
                MultiplyMatrices4x4AliasSafe(rotation, controller->matrices[0], rotation);
                PackFloatMatrixToRspFixed(rotation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(cursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(cursor++, g_adWeaponRotatingBeamCenter);
            }
            basePivotY = 0.000547f;
            BuildXRotationMatrixDegrees(rotation, controller->baseHingeAngle);
            basePivotX = 0;
            basePivotZ = (-16.887661f);
            CopyMatrixWithAddedTranslation(
                rotation, controller->matrices[1], basePivotX, basePivotY, basePivotZ);
            BuildXRotationMatrixDegrees(localMatrix, controller->tipHingeAngle);
            CopyMatrixWithAddedTranslation(
                localMatrix, orientation, 0.11115600168704987f, 6.672368049621582f, (-0.584679f));
            MultiplyMatrices4x4AliasSafe(orientation, rotation, orientation);
            CopyMatrixWithAddedTranslation(
                orientation, controller->matrices[2], basePivotX, basePivotY, basePivotZ);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRotatingBeamBase);
            BuildYRotationMatrixDegrees(rotation, 120);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], rotation, controller->matrices[1]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRotatingBeamBase);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], rotation, controller->matrices[1]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRotatingBeamBase);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[2], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRotatingBeamTip);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[2], rotation, controller->matrices[2]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[2], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRotatingBeamTip);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[2], rotation, controller->matrices[2]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[2], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRotatingBeamTip);
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            scale = 0.5f;
            BuildScaleMatrix4x4(orientation, scale, scale, scale);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, rotation);
            for (i = 0; i < WEAPON_ROTATING_BEAM_GLOW_POINT_COUNT; ++i) {
                TransformPointByAffineMatrix(
                    controller->matrices[g_adWeaponRotatingBeamGlowPoints[i].matrixIndex],
                    g_adWeaponRotatingBeamGlowPoints[i].position,
                    transformed);
                CopyMatrixWithAddedTranslation(rotation,
                                               orientation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gDPSetPrimColor(
                    effectCursor++, 0, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, 255);
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            }
            if (controller->phase != 5 && (f64)controller->effect.rotatingBeam.elapsedFrames == 0) {
                delta[0] = 0;
                delta[1] = (f32)((f64)controller->attachmentVerticalOffset + 35.0);
                delta[2] = 0;
                TransformPointByAffineMatrix(controller->matrices[3], delta, transformed);
                CopyMatrixWithAddedTranslation(rotation,
                                               orientation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gDPSetPrimColor(
                    effectCursor++, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, 0, 255);
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            }
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        }
        case 28: {
            f32 scale;

            controller->renderable.position[0] += racer->position[0];
            controller->renderable.position[1] += racer->position[1];
            controller->renderable.position[2] += racer->position[2];
            BuildDirectionUpOrientationMatrixF(controller->matrices[0],
                                               aimX,
                                               aimY,
                                               aimZ,
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[0],
                controller->matrices[1],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[1],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            switch (controller->phase) {
            case 2:
            case 3:
            case 12:
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
                break;
            default:
                alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
                break;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponAimedFixedBody);
            BuildDirectionUpOrientationMatrixF(rotation,
                                               controller->effect.aimed.direction[0],
                                               controller->effect.aimed.direction[1],
                                               controller->effect.aimed.direction[2],
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            CopyMatrixWithAddedTranslation(
                rotation,
                orientation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponAimedBody);
            BuildZRotationMatrixDegrees(localMatrix, controller->tipHingeAngle);
            CopyMatrixWithAddedTranslation(
                localMatrix, orientation, 20.152786f, (-2.744297f), 11.232833f);
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[0], controller->matrices[1]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[1],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponAimedPositiveBase);
            BuildZRotationMatrixDegrees(rotation, controller->secondaryTipHingeAngle);
            CopyMatrixWithAddedTranslation(
                rotation, orientation, 21.965171813964844f, (-0.000101f), 3.137878f);
            MultiplyMatrices4x4AliasSafe(orientation, localMatrix, rotation);
            CopyMatrixWithAddedTranslation(
                rotation, orientation, 20.152786f, (-2.744297f), 11.232833f);
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[0], controller->matrices[2]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[2],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponAimedPositiveTip);
            BuildZRotationMatrixDegrees(localMatrix, -controller->tipHingeAngle);
            CopyMatrixWithAddedTranslation(
                localMatrix, orientation, (-19.855186f), (-2.744305f), 11.494319f);
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[0], controller->matrices[3]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[3],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponAimedNegativeBase);
            BuildZRotationMatrixDegrees(rotation, -controller->secondaryTipHingeAngle);
            CopyMatrixWithAddedTranslation(
                rotation, orientation, -22.48809814453125f, (-0.000101f), 3.137878f);
            MultiplyMatrices4x4AliasSafe(orientation, localMatrix, rotation);
            CopyMatrixWithAddedTranslation(
                rotation, orientation, (-19.855186f), (-2.744305f), 11.494319f);
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[0], controller->matrices[4]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[4],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponAimedNegativeTip);
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            scale = 0.5f;
            BuildScaleMatrix4x4(orientation, scale, scale, scale);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, rotation);
            for (i = 0; i < WEAPON_AIMED_GLOW_POINT_COUNT; ++i) {
                TransformPointByAffineMatrix(
                    controller->matrices[g_adWeaponAimedGlowPoints[i].matrixIndex],
                    g_adWeaponAimedGlowPoints[i].position,
                    transformed);
                CopyMatrixWithAddedTranslation(rotation,
                                               orientation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                if (i >= WEAPON_AIMED_GLOW_POINT_COUNT) {
                    gDPSetPrimColor(
                        effectCursor++, 0, 0, 0, 0, GenerateBoundedGameRandom(128) + 128, 255);
                } else {
                    gDPSetPrimColor(
                        effectCursor++, 0, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, 255);
                }
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            }
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        }
        case 29: {
            f32 scale;

            controller->renderable.position[0] += racer->position[0];
            controller->renderable.position[1] += racer->position[1];
            controller->renderable.position[2] += racer->position[2];
            scale = 0.7f;
            BuildScaleMatrix4x4(rotation, scale, scale, scale);
            BuildDirectionUpOrientationMatrixF(controller->matrices[0],
                                               aimX,
                                               aimY,
                                               aimZ,
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            MultiplyMatrices4x4AliasSafe(
                rotation, controller->matrices[0], controller->matrices[0]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[0],
                controller->matrices[1],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[1],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            switch (controller->phase) {
            case 2:
            case 3:
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
                break;
            default:
                alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
                break;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponScaledArticulatedBody);
            BuildZRotationMatrixDegrees(localMatrix, controller->baseHingeAngle);
            CopyMatrixWithAddedTranslation(
                localMatrix, orientation, 26.046509f, (-5.436803f), (-17.197262f));
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[0], controller->matrices[1]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[1],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponScaledArticulatedPositiveBase);
            BuildZRotationMatrixDegrees(rotation, controller->tipHingeAngle);
            CopyMatrixWithAddedTranslation(
                rotation, orientation, 50.09956359863281f, -0.4971829950809479f, (-0.000015f));
            MultiplyMatrices4x4AliasSafe(orientation, localMatrix, rotation);
            CopyMatrixWithAddedTranslation(
                rotation, orientation, 26.046509f, (-5.436803f), (-17.197262f));
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[0], controller->matrices[2]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[2],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponScaledArticulatedPositiveTip);
            BuildZRotationMatrixDegrees(localMatrix, -controller->baseHingeAngle);
            CopyMatrixWithAddedTranslation(
                localMatrix, orientation, (-25.723932f), (-5.467162f), (-17.197262f));
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[0], controller->matrices[3]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[3],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponScaledArticulatedNegativeBase);
            BuildZRotationMatrixDegrees(rotation, -controller->tipHingeAngle);
            CopyMatrixWithAddedTranslation(
                rotation, orientation, -50.23935317993164f, -1.0549349784851074f, (-0.000034f));
            MultiplyMatrices4x4AliasSafe(orientation, localMatrix, rotation);
            CopyMatrixWithAddedTranslation(
                rotation, orientation, (-25.723932f), (-5.467162f), (-17.197262f));
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[0], controller->matrices[4]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[4],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponScaledArticulatedNegativeTip);
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            for (i = 0; i < WEAPON_SCALED_ARTICULATED_GLOW_POINT_COUNT; ++i) {
                TransformPointByAffineMatrix(
                    controller->matrices[g_adWeaponScaledArticulatedGlowPoints[i].matrixIndex],
                    g_adWeaponScaledArticulatedGlowPoints[i].position,
                    transformed);
                CopyMatrixWithAddedTranslation(rotation,
                                               orientation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gDPSetPrimColor(
                    effectCursor++, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, 0, 255);
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            }
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        }
        default:
            break;
        }
        switch (controller->phase) {
        case WEAPON_CONTROLLER_DEPLOYING:
        case WEAPON_CONTROLLER_DETACHED:
            g_pAlternateDisplayListCursor = cursor;
            break;
        default:
            g_pGraphicsCommandWriteCursor = cursor;
            break;
        }
    }
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
