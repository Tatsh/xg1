#include "weaponupdate.h"

#include "n64/rotatingbeamcreate.h"
#include "portal.h"

/*
 * @ghidraAddress USA: 0x800c6978
 * @stub
 * Weapon identifiers, effect layouts, and instruction matching remain unfinished.
 */
void UpdateRacerWeaponController(WeaponUpdateControllerCandidate *controller,
                                 SceneObject *previous) {
    WeaponUpdateRacerCandidate *racer = controller->racer;
    WeaponUpdateRacerCandidate *other;
    f32 impact[3];
    f32 direction[3];
    f32 origin[3];
    f32 endpoint[3];
    f32 separation[3];
    s32 articulatedMasks[4] = {0, 1, 5, 21};
    s32 singleHingeMasks[5] = {0, 4, 12, 14, 30};
    s32 opposingMasks[6] = {0, 16, 20, 28, 30, 31};
    f32 target[3];
    f32 speed;
    f32 amplitude;
    f32 nextHeight;
    f32 projectedDistance;
    f32 distance;
    f32 velocityScale;
    s32 hit;
    s32 anyActive;
    s32 hingeLimit;
    f32 addedUp;
    f32 addedForward;
    f32 addedWeight;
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
            racer->upVector[0] * g_flWeaponDeployUpOffset -
            racer->weaponAimDirection[0] * g_flWeaponDeployForwardOffset;
        controller->deploymentOffset[1] =
            racer->upVector[1] * g_flWeaponDeployUpOffset -
            racer->weaponAimDirection[1] * g_flWeaponDeployForwardOffset;
        controller->deploymentOffset[2] =
            racer->upVector[2] * g_flWeaponDeployUpOffset -
            racer->weaponAimDirection[2] * g_flWeaponDeployForwardOffset;
        controller->transitionWeight = 0;
        controller->motionOscillation = 0;
        controller->motionOscillationAngle = 0;
        controller->attachmentVerticalOffset = 0;
        controller->updateHingeMatrices = 1;
        controller->mountConfiguration =
            g_apWeaponMountConfigurationsByType[controller->weaponType];
        controller->activeMountMask = controller->mountConfiguration->activeMountMask;
        memcpy(controller->renderable.position, racer->chassisEndpoints[0], sizeof(f32) * 3);
        controller->unrecoveredAttachmentWeight = g_flWeaponDeployInitialUpWeight;
        racer->nPendingWeapon = -1;
        switch (controller->weaponType) {
        case 22:
        case 23:
        case 24:
        case 25:
            controller->baseHingeAngle = g_flLauncherInitialYaw;
            controller->tipHingeAngle = g_flLauncherInitialTip;
            controller->secondaryTipHingeAngle = g_flLauncherInitialYaw;
            controller->attachmentVerticalOffset = g_flLauncherInitialHeight;
            for (i = 0; i < WEAPON_UPDATE_MOUNT_SLOT_COUNT; ++i) {
                controller->effect.launcher.slotStates[i] =
                    ((controller->activeMountMask >> i) & 1) ? 0 :
                                                               WEAPON_UPDATE_MOUNT_SLOT_INACTIVE;
            }
            controller->effect.launcher.slotStates[0] = 2;
            controller->effect.launcher.slotStates[1] = 1;
            controller->effect.launcher.coverOffsets[0] = 0;
            controller->effect.launcher.coverOffsets[1] = 0;
            controller->effect.launcher.retractionOffsets[0] = g_flLauncherInitialRetractionOffset;
            controller->effect.launcher.retractionOffsets[1] = g_flLauncherInitialRetractionOffset;
            break;
        case 9:
        case 14:
        case 19:
            controller->baseHingeAngle = g_flArticulatedInitialYaw;
            controller->tipHingeAngle = g_flArticulatedInitialTip;
            break;
        case 10:
        case 15:
        case 20:
            controller->baseHingeAngle = g_flSingleHingeInitialYaw;
            controller->tipHingeAngle = 0;
            break;
        case 11:
        case 16:
        case 21:
            controller->baseHingeAngle = g_flOpposingInitialYaw;
            controller->tipHingeAngle = g_flOpposingInitialTip;
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 12:
        case 13:
        case 17:
        case 18:
            controller->baseHingeAngle = g_flFixedHingeInitialAngle;
            controller->tipHingeAngle = g_flFixedHingeInitialAngle;
            break;
        case 4:
            controller->effect.launcher.coverOffsets[0] = 0;
            controller->effect.launcher.coverOffsets[1] = 0;
            controller->attachmentVerticalOffset = g_flRisingMountInitialHeight;
            /* Fall through. */
        case 0:
        case 30:
            controller->baseHingeAngle = 0;
            controller->tipHingeAngle = g_flRisingMountInitialTip;
            break;
        case 1:
            controller->baseHingeAngle = 0;
            controller->tipHingeAngle = g_flAimedInitialTip;
            controller->secondaryTipHingeAngle = g_flAimedInitialSecondaryTip;
            controller->attachmentVerticalOffset = g_flAimedInitialHeight;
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
            controller->effect.rotatingBeam.elapsedFrames = 0;
            controller->tipHingeAngle = 0;
            controller->secondaryTipHingeAngle = 0;
            controller->baseHingeAngle = g_flRetractingInitialYaw;
            controller->attachmentVerticalOffset = g_flRetractingInitialHeight;
            break;
        }
        break;
    case WEAPON_UPDATE_DEPLOYING:
        controller->unrecoveredAttachmentWeight =
            (f32)((f64)controller->unrecoveredAttachmentWeight + g_dWeaponDeployUpWeightStep);
        if ((f64)controller->unrecoveredAttachmentWeight > g_dWeaponDeployUpWeightMaximumTest) {
            controller->unrecoveredAttachmentWeight = g_flWeaponDeployUpWeightMaximum;
        }
        memcpy(controller->renderable.position, racer->chassisEndpoints[1], sizeof(f32) * 3);
        controller->transitionWeight += WEAPON_UPDATE_DEPLOY_WEIGHT_STEP;
        if (controller->transitionWeight > WEAPON_UPDATE_DEPLOY_WEIGHT_MAXIMUM) {
            controller->transitionWeight = 0;
            switch (controller->weaponType) {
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
            }
        }
        switch (controller->weaponType) {
        case 1:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + g_dAimedDeployYawStep);
            break;
        case 0:
            break;
        case 2:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + g_dSimpleMountYawStep);
            break;
        case 3:
            controller->secondaryTipHingeAngle =
                (f32)((f64)controller->secondaryTipHingeAngle + g_dRetractingDeploySecondaryStep);
            break;
        case 4:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + g_dSpinningMountDeployYawStep);
            if (controller->baseHingeAngle >= g_flSpinningMountYawPeriod) {
                controller->baseHingeAngle -= g_flSpinningMountYawPeriod;
            }
            break;
        case 26:
        case 27:
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + g_dOpposingDeployTipStep);
            if ((f64)controller->tipHingeAngle >= g_dOpposingDeployTipLimit) {
                controller->tipHingeAngle = 0;
                controller->secondaryTipHingeAngle += g_flOpposingDeploySecondaryStep;
                if (controller->secondaryTipHingeAngle > g_flOpposingDeploySecondaryLimit) {
                    controller->secondaryTipHingeAngle = 0;
                }
            }
            break;
        case 28:
            controller->effect.aimed.direction[0] = racer->weaponAimDirection[0];
            controller->effect.aimed.direction[1] = racer->weaponAimDirection[1];
            controller->effect.aimed.direction[2] = racer->weaponAimDirection[2];
            break;
        case 29:
            if (controller->phase != WEAPON_UPDATE_READY) {
                controller->baseHingeAngle =
                    InterpolateFloatWith4096Weight(g_flRisingDeployAngleStart,
                                                   g_flRisingDeployYawTarget,
                                                   (f32)(controller->transitionWeight >> 3));
                controller->tipHingeAngle =
                    InterpolateFloatWith4096Weight(g_flRisingDeployAngleStart,
                                                   g_flRisingDeployTipTarget,
                                                   (f32)(controller->transitionWeight >> 3));
            }
            break;
        case 31:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + g_dRotatingDeployYawStep);
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + g_dRotatingDeployTipStep);
            controller->secondaryTipHingeAngle =
                (f32)((f64)controller->secondaryTipHingeAngle + g_dRotatingDeploySecondaryStep);
            break;
        case 33:
            controller->baseHingeAngle += controller->tipHingeAngle;
            break;
        }
        break;
    case WEAPON_UPDATE_RETRACTING:
        memcpy(controller->renderable.position, racer->chassisEndpoints[1], sizeof(f32) * 3);
        controller->unrecoveredAttachmentWeight =
            (f32)((f64)controller->unrecoveredAttachmentWeight - g_dWeaponRetractUpWeightStep);
        if ((f64)controller->unrecoveredAttachmentWeight < g_dWeaponRetractUpWeightMinimumTest) {
            controller->unrecoveredAttachmentWeight = g_flWeaponRetractUpWeightMinimum;
        }
        complete = 0;
        switch (controller->mountConfiguration->animationType) {
        case 0:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + g_dSerialHingeRetractionStep);
            if ((f64)controller->baseHingeAngle > g_dSerialHingeRetractionLimit) {
                controller->tipHingeAngle =
                    (f32)((f64)controller->tipHingeAngle + g_dSerialTipRetractionStep);
                controller->baseHingeAngle = g_flSerialHingeRetractionLimit;
                if ((f64)controller->tipHingeAngle > g_dSerialHingeRetractionLimit) {
                    complete = 1;
                }
            }
            break;
        case 1:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + g_dRisingRetractionYawStep);
            controller->tipHingeAngle =
                InterpolateFloatWith4096Weight(controller->tipHingeAngle,
                                               g_flRisingRetractionTipTarget,
                                               g_flRisingRetractionWeight);
            controller->attachmentVerticalOffset =
                InterpolateFloatWith4096Weight(controller->attachmentVerticalOffset,
                                               g_flRisingRetractionHeightTarget,
                                               g_flRisingRetractionWeight);
            if ((f64)controller->tipHingeAngle >= 0) {
                controller->tipHingeAngle = 0;
                controller->attachmentVerticalOffset = 0;
                complete = 1;
            }
            break;
        case 2:
            controller->baseHingeAngle =
                InterpolateFloatWith4096Weight(controller->baseHingeAngle,
                                               g_flOpposingRetractionYawTarget,
                                               g_flOpposingRetractionWeight);
            controller->attachmentVerticalOffset =
                InterpolateFloatWith4096Weight(controller->attachmentVerticalOffset,
                                               g_flOpposingRetractionHeightTarget,
                                               g_flOpposingRetractionWeight);
            if ((f64)controller->baseHingeAngle <= g_dOpposingRetractionYawLimitTest) {
                controller->baseHingeAngle = g_flOpposingRetractionYawLimit;
                controller->attachmentVerticalOffset = 0;
                complete = 1;
            }
            break;
        case 3:
            controller->baseHingeAngle =
                InterpolateFloatWith4096Weight(controller->baseHingeAngle,
                                               g_flSingleHingeRetractionYawTarget,
                                               (f32)WEAPON_UPDATE_RETRACTION_INTERPOLATION_WEIGHT);
            if ((f64)controller->baseHingeAngle >= g_dSingleHingeRetractionYawLimitTest) {
                controller->baseHingeAngle = g_flSingleHingeRetractionYawLimit;
                complete = 1;
            }
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + g_dSingleHingeRetractionTipStep);
            if ((f64)controller->tipHingeAngle >= g_dSingleHingeRetractionTipReset) {
                controller->tipHingeAngle = 0;
                controller->secondaryTipHingeAngle = (f32)((f64)controller->secondaryTipHingeAngle +
                                                           g_dSingleHingeRetractionTipStep);
                if ((f64)controller->secondaryTipHingeAngle >
                    g_dSingleHingeRetractionSecondaryLimit) {
                    controller->secondaryTipHingeAngle = 0;
                }
            }
            break;
        case 4:
            controller->tipHingeAngle = InterpolateFloatWith4096Weight(
                controller->tipHingeAngle, g_flAimedRetractionTipTarget, g_flAimedRetractionWeight);
            if ((f64)controller->tipHingeAngle > g_dAimedRetractionTipLimitTest) {
                controller->tipHingeAngle = g_flAimedRetractionTipLimit;
            }
            controller->secondaryTipHingeAngle =
                InterpolateFloatWith4096Weight(controller->secondaryTipHingeAngle,
                                               g_flAimedRetractionSecondaryTarget,
                                               g_flAimedRetractionWeight);
            if ((f64)controller->secondaryTipHingeAngle < g_dAimedRetractionSecondaryLimitTest) {
                controller->tipHingeAngle = g_flAimedRetractionFinalTip;
                controller->secondaryTipHingeAngle = g_flAimedRetractionFinalSecondary;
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
            (f32)((f64)controller->unrecoveredAttachmentWeight - g_dWeaponReadyUpWeightStep);
        if ((f64)controller->unrecoveredAttachmentWeight < g_dWeaponReadyUpWeightMinimumTest) {
            controller->unrecoveredAttachmentWeight = g_flWeaponReadyUpWeightMinimum;
        }
        speed = __builtin_sqrtf(racer->velocity[0] * racer->velocity[0] +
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
                    if (racer->storedPortalProgress != PORTAL_RETURN_DISABLED) {
                        racer->storedPortalProgress = PORTAL_RETURN_DISABLED;
                    } else {
                        racer->storedPortalProgress = racer->trackProbe.path.progress;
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
                    controller->phase = WEAPON_UPDATE_SPINNING;
                    controller->transitionWeight = WEAPON_UPDATE_SPIN_DURATION;
                    controller->soundEffectHandle =
                        QueueCallbackSoundEffect(WEAPON_SOUND_SPIN,
                                                 HandleTrackedSourceSpatialSound,
                                                 (u32)(unsigned long)racer,
                                                 0);
                    break;
                case 33:
                    controller->transitionWeight = WEAPON_UPDATE_CLOAK_DURATION;
                    controller->phase = WEAPON_UPDATE_CLOAKING;
                    if (racer->soundRacerIndex < g_nRaceLocalPlayerCount) {
                        controller->soundEffectHandle =
                            QueueCallbackSoundEffect(WEAPON_SOUND_CLOAK,
                                                     HandleTrackedSourceSpatialSound,
                                                     (u32)(unsigned long)racer,
                                                     0);
                    } else {
                        controller->soundEffectHandle = -1;
                    }
                    break;
                case 28:
                    CreateRacerSpeedSiphonBeam(racer);
                    controller->phase = WEAPON_UPDATE_SPEED_SIPHON;
                    controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
                    controller->activeMountMask = 0;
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
        if (speed > g_flWeaponOscillationSpeedLimit) {
            speed = g_flWeaponOscillationSpeedLimit;
        }
        amplitude =
            (f32)((f64)(g_flWeaponOscillationSpeedLimit - speed) * g_dWeaponOscillationSpeedScale);
        memcpy(controller->renderable.position, racer->chassisEndpoints[1], sizeof(f32) * 3);
        controller->motionOscillationAngle =
            (controller->motionOscillationAngle + WEAPON_UPDATE_OSCILLATION_ANGLE_STEP) &
            WEAPON_UPDATE_ANGLE_MASK;
        controller->motionOscillation =
            (f32)((f64)((f32)sins(controller->motionOscillationAngle) * amplitude) *
                  g_dWeaponOscillationSineScale);
        switch (controller->weaponType) {
        case 4:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + g_dSpinningMountDeployYawStep);
            if (controller->baseHingeAngle >= g_flSpinningMountYawPeriod) {
                controller->baseHingeAngle -= g_flSpinningMountYawPeriod;
            }
            break;
        case 1:
            nextHeight =
                (f32)((f64)controller->attachmentVerticalOffset - g_dRisingReadyHeightStep);
            controller->baseHingeAngle += controller->attachmentVerticalOffset;
            controller->attachmentVerticalOffset = nextHeight;
            if ((f64)controller->attachmentVerticalOffset <= g_dRisingReadyHeightLimitTest) {
                controller->attachmentVerticalOffset = g_flRisingReadyHeightReset;
            }
            break;
        case 31:
        case 32:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + g_dRotatingReadyYawStep);
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + g_dRotatingReadyTipStep);
            controller->secondaryTipHingeAngle =
                (f32)((f64)controller->secondaryTipHingeAngle + g_dRotatingReadySecondaryStep);
            break;
        case 26:
        case 27:
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + g_dOpposingReadyTipStep);
            if ((f64)controller->tipHingeAngle >= g_dOpposingReadyTipLimit) {
                controller->tipHingeAngle = 0;
                controller->secondaryTipHingeAngle += g_flOpposingDeploySecondaryStep;
                if (controller->secondaryTipHingeAngle > g_flOpposingDeploySecondaryLimit) {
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
                (f32)((f64)controller->baseHingeAngle + g_dSimpleMountYawStep);
            break;
        case 3:
            controller->secondaryTipHingeAngle =
                (f32)((f64)controller->secondaryTipHingeAngle + g_dRetractingReadySecondaryStep);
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
        if (controller->effect.beam.lengthScale[0] < g_flSweepLengthGrowthLimit) {
            controller->effect.beam.lengthScale[0] =
                (f32)((f64)controller->effect.beam.lengthScale[0] + g_dFirstSweepLengthStep);
        }
        if (controller->effect.beam.lengthScale[1] < g_flSweepLengthGrowthLimit) {
            controller->effect.beam.lengthScale[1] =
                (f32)((f64)controller->effect.beam.lengthScale[1] + g_dSecondSweepLengthStep);
        }
        impact[0] = racer->gravity.acceleration[0];
        impact[1] = racer->gravity.acceleration[1];
        impact[2] = racer->gravity.acceleration[2];
        CrossProductWithXAxisFallback(racer->weaponAimDirection, impact, direction);
        NormalizeVectorComponentsOrZero(&direction[0], &direction[1], &direction[2]);
        origin[0] = (f32)((f64)(racer->position[0] + controller->addedOffset[0]) +
                          (f64)direction[0] * g_dFirstSweepOriginOffset);
        origin[1] = (f32)((f64)(racer->position[1] + controller->addedOffset[1]) +
                          (f64)direction[1] * g_dFirstSweepOriginOffset);
        origin[2] = (f32)((f64)(racer->position[2] + controller->addedOffset[2]) +
                          (f64)direction[2] * g_dFirstSweepOriginOffset);
        endpoint[0] = (f32)((f64)origin[0] + (f64)direction[0] * g_dFirstSweepWorldLengthScale *
                                                 (f64)controller->effect.beam.lengthScale[0]);
        endpoint[1] = (f32)((f64)origin[1] + (f64)direction[1] * g_dFirstSweepWorldLengthScale *
                                                 (f64)controller->effect.beam.lengthScale[0]);
        endpoint[2] = (f32)((f64)origin[2] + (f64)direction[2] * g_dFirstSweepWorldLengthScale *
                                                 (f64)controller->effect.beam.lengthScale[0]);
        hit = 0;
        controller->effect.beam.impactFlashState[0] = 0;
        for (i = 0; i < g_nCollisionRacerLimit; ++i) {
            other = (WeaponUpdateRacerCandidate *)&g_adRacerPhysicsStates[i];
            if (other == racer) {
                continue;
            }
            separation[0] = other->position[0] - origin[0];
            separation[1] = other->position[1] - origin[1];
            separation[2] = other->position[2] - origin[2];
            projectedDistance = DotProduct3(separation, direction);
            if ((f64)projectedDistance > 0.0 &&
                (f64)projectedDistance <
                    (f64)controller->effect.beam.lengthScale[0] * g_dFirstSweepRacerHitRangeScale) {
                separation[0] = direction[0] * projectedDistance + racer->position[0];
                separation[1] = direction[1] * projectedDistance + racer->position[1];
                separation[2] = direction[2] * projectedDistance + racer->position[2];
                separation[0] = other->position[0] - separation[0];
                separation[1] = other->position[1] - separation[1];
                separation[2] = other->position[2] - separation[2];
                distance =
                    __builtin_sqrtf(separation[0] * separation[0] + separation[1] * separation[1] +
                                    separation[2] * separation[2]);
                if ((f64)distance < g_dFirstSweepRacerHitRadius) {
                    impact[0] = -direction[0];
                    impact[1] = -direction[1];
                    impact[2] = -direction[2];
                    ApplyRacerImpactDamage(
                        (RacerPhysicsStateCandidate *)other, impact, g_flFirstSweepImpactDamage);
                    velocityScale =
                        (f32)((f64)other->weaponEnergy * g_dFirstSweepEnergyVelocityScale);
                    other->velocity[0] *= velocityScale;
                    other->velocity[1] *= velocityScale;
                    other->velocity[2] *= velocityScale;
                    other->previousVelocity[0] *= velocityScale;
                    other->previousVelocity[1] *= velocityScale;
                    other->previousVelocity[2] *= velocityScale;
                    controller->effect.beam.lengthScale[0] =
                        (f32)(((f64)projectedDistance - g_dFirstSweepImpactLengthInset) *
                              g_dFirstSweepImpactLengthScale);
                    controller->effect.beam.endPositions[0][0] =
                        (f32)((f64)origin[0] +
                              (f64)direction[0] * ((f64)controller->effect.beam.lengthScale[0] *
                                                   g_dFirstSweepImpactWorldScale));
                    controller->effect.beam.endPositions[0][1] =
                        (f32)((f64)origin[1] +
                              (f64)direction[1] * ((f64)controller->effect.beam.lengthScale[0] *
                                                   g_dFirstSweepImpactWorldScale));
                    controller->effect.beam.endPositions[0][2] =
                        (f32)((f64)origin[2] +
                              (f64)direction[2] * ((f64)controller->effect.beam.lengthScale[0] *
                                                   g_dFirstSweepImpactWorldScale));
                    controller->effect.beam.impactFlashState[0] = g_flFirstSweepImpactDamage;
                    hit = 1;
                    break;
                }
            }
        }
        if (!hit && ResolveCurrentTrackSegmentCollision(origin, endpoint, impact)) {
            controller->effect.beam.impactFlashState[0] = g_flFirstSweepTrackImpactFlash;
            memcpy(controller->effect.beam.endPositions[0], endpoint, sizeof(f32) * 3);
            endpoint[0] -= origin[0];
            endpoint[1] -= origin[1];
            endpoint[2] -= origin[2];
            distance = __builtin_sqrtf(endpoint[0] * endpoint[0] + endpoint[1] * endpoint[1] +
                                       endpoint[2] * endpoint[2]);
            controller->effect.beam.lengthScale[0] =
                (f32)((f64)distance * g_dFirstSweepTrackLengthScale);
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
        origin[0] = (f32)((f64)origin[0] + (f64)direction[0] * g_dSecondSweepOriginOffset);
        origin[1] = (f32)((f64)origin[1] + (f64)direction[1] * g_dSecondSweepOriginOffset);
        origin[2] = (f32)((f64)origin[2] + (f64)direction[2] * g_dSecondSweepOriginOffset);
        endpoint[0] = (f32)((f64)origin[0] + (f64)direction[0] * g_dSecondSweepWorldLengthScale *
                                                 (f64)controller->effect.beam.lengthScale[1]);
        endpoint[1] = (f32)((f64)origin[1] + (f64)direction[1] * g_dSecondSweepWorldLengthScale *
                                                 (f64)controller->effect.beam.lengthScale[1]);
        endpoint[2] = (f32)((f64)origin[2] + (f64)direction[2] * g_dSecondSweepWorldLengthScale *
                                                 (f64)controller->effect.beam.lengthScale[1]);
        hit = 0;
        controller->effect.beam.impactFlashState[1] = 0;
        for (i = 0; i < g_nCollisionRacerLimit; ++i) {
            other = (WeaponUpdateRacerCandidate *)&g_adRacerPhysicsStates[i];
            if (other == racer) {
                continue;
            }
            separation[0] = other->position[0] - origin[0];
            separation[1] = other->position[1] - origin[1];
            separation[2] = other->position[2] - origin[2];
            projectedDistance = DotProduct3(separation, direction);
            if ((f64)projectedDistance > 0.0 &&
                (f64)projectedDistance < (f64)controller->effect.beam.lengthScale[1] *
                                             g_dSecondSweepRacerHitRangeScale) {
                separation[0] = direction[0] * projectedDistance + racer->position[0];
                separation[1] = direction[1] * projectedDistance + racer->position[1];
                separation[2] = direction[2] * projectedDistance + racer->position[2];
                separation[0] = other->position[0] - separation[0];
                separation[1] = other->position[1] - separation[1];
                separation[2] = other->position[2] - separation[2];
                distance =
                    __builtin_sqrtf(separation[0] * separation[0] + separation[1] * separation[1] +
                                    separation[2] * separation[2]);
                if ((f64)distance < g_dSecondSweepRacerHitRadius) {
                    impact[0] = -direction[0];
                    impact[1] = -direction[1];
                    impact[2] = -direction[2];
                    ApplyRacerImpactDamage(
                        (RacerPhysicsStateCandidate *)other, impact, g_flSecondSweepImpactDamage);
                    velocityScale =
                        (f32)((f64)other->weaponEnergy * g_dSecondSweepEnergyVelocityScale);
                    other->velocity[0] *= velocityScale;
                    other->velocity[1] *= velocityScale;
                    other->velocity[2] *= velocityScale;
                    other->previousVelocity[0] *= velocityScale;
                    other->previousVelocity[1] *= velocityScale;
                    other->previousVelocity[2] *= velocityScale;
                    controller->effect.beam.lengthScale[1] =
                        (f32)(((f64)projectedDistance - g_dSecondSweepImpactLengthInset) *
                              g_dSecondSweepImpactLengthScale);
                    controller->effect.beam.endPositions[1][0] =
                        (f32)((f64)origin[0] +
                              (f64)direction[0] * ((f64)controller->effect.beam.lengthScale[1] *
                                                   g_dSecondSweepImpactWorldScale));
                    controller->effect.beam.endPositions[1][1] =
                        (f32)((f64)origin[1] +
                              (f64)direction[1] * ((f64)controller->effect.beam.lengthScale[1] *
                                                   g_dSecondSweepImpactWorldScale));
                    controller->effect.beam.endPositions[1][2] =
                        (f32)((f64)origin[2] +
                              (f64)direction[2] * ((f64)controller->effect.beam.lengthScale[1] *
                                                   g_dSecondSweepImpactWorldScale));
                    controller->effect.beam.impactFlashState[1] = g_flSecondSweepImpactDamage;
                    hit = 1;
                    break;
                }
            }
        }
        if (!hit && ResolveCurrentTrackSegmentCollision(origin, endpoint, impact)) {
            controller->effect.beam.impactFlashState[1] = g_flSecondSweepTrackImpactFlash;
            memcpy(controller->effect.beam.endPositions[1], endpoint, sizeof(f32) * 3);
            endpoint[0] -= origin[0];
            endpoint[1] -= origin[1];
            endpoint[2] -= origin[2];
            distance = __builtin_sqrtf(endpoint[0] * endpoint[0] + endpoint[1] * endpoint[1] +
                                       endpoint[2] * endpoint[2]);
            controller->effect.beam.lengthScale[1] =
                (f32)((f64)distance * g_dSecondSweepTrackLengthScale);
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
            (f32)((f64)controller->baseHingeAngle + g_dSweepingBeamYawStep);
        if (controller->baseHingeAngle >= g_flSweepingBeamYawPeriod) {
            controller->baseHingeAngle -= g_flSweepingBeamYawPeriod;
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
                              g_dLauncherRetractionStep);
                    if (controller->secondaryTipHingeAngle < (f32)hingeLimit) {
                        controller->secondaryTipHingeAngle =
                            (f32)((f64)controller->secondaryTipHingeAngle +
                                  g_dLauncherHingeAndCoverStep);
                    } else {
                        controller->secondaryTipHingeAngle = (f32)hingeLimit;
                        controller->effect.launcher.slotStates[i] = WEAPON_LAUNCHER_SLOT_OPENING;
                        controller->effect.launcher.retractionOffsets[1] = 0;
                        controller->effect.launcher.unrecoveredEmissionFrames[1] =
                            g_flOddLauncherEmissionFrames;
                        impact[0] = g_flOddLauncherProjectileOffsetX;
                        impact[1] = g_flOddLauncherProjectileOffsetY;
                        impact[2] = g_flOddLauncherProjectileOffsetZ;
                        CreateBallisticRacerProjectile(racer,
                                                       controller->renderable.position,
                                                       impact,
                                                       controller->baseHingeAngle);
                        racer->weaponActivityFrames = WEAPON_UPDATE_ACTIVITY_FRAMES;
                    }
                } else {
                    controller->effect.launcher.retractionOffsets[0] =
                        (f32)((f64)controller->effect.launcher.retractionOffsets[0] -
                              g_dLauncherRetractionStep);
                    if (controller->tipHingeAngle > (f32)-hingeLimit) {
                        controller->tipHingeAngle =
                            (f32)((f64)controller->tipHingeAngle - g_dLauncherHingeAndCoverStep);
                    } else {
                        controller->tipHingeAngle = (f32)-hingeLimit;
                        controller->effect.launcher.slotStates[i] = WEAPON_LAUNCHER_SLOT_OPENING;
                        controller->effect.launcher.retractionOffsets[0] = 0;
                        controller->effect.launcher.unrecoveredEmissionFrames[0] =
                            g_flEvenLauncherEmissionFrames;
                        impact[0] = g_flEvenLauncherProjectileOffsetX;
                        impact[1] = g_flEvenLauncherProjectileOffsetY;
                        impact[2] = g_flEvenLauncherProjectileOffsetZ;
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
                              g_dOddLauncherCoverOpenStep);
                    if ((f64)controller->effect.launcher.coverOffsets[1] <=
                        g_dOddLauncherCoverOpenLimitTest) {
                        controller->effect.launcher.coverOffsets[1] = g_flOddLauncherCoverOpenLimit;
                        controller->effect.launcher.slotStates[i] = WEAPON_LAUNCHER_SLOT_CLOSING;
                        controller->effect.launcher.unrecoveredEmissionFrames[1] = 0;
                    }
                } else {
                    controller->effect.launcher.coverOffsets[0] =
                        (f32)((f64)controller->effect.launcher.coverOffsets[0] -
                              g_dEvenLauncherCoverOpenStep);
                    if ((f64)controller->effect.launcher.coverOffsets[0] <=
                        g_dEvenLauncherCoverOpenLimitTest) {
                        controller->effect.launcher.coverOffsets[0] =
                            g_flEvenLauncherCoverOpenLimit;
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
                              g_dLauncherHingeAndCoverStep);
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
                            g_flOddLauncherRetractionReset;
                    }
                } else {
                    controller->effect.launcher.coverOffsets[0] =
                        (f32)((f64)controller->effect.launcher.coverOffsets[0] +
                              g_dLauncherHingeAndCoverStep);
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
                            g_flEvenLauncherRetractionReset;
                    }
                }
                break;
            }
            if (i & 1) {
                hingeLimit += WEAPON_LAUNCHER_HINGE_LIMIT_STEP;
            }
        }
        if (!anyActive) {
            controller->phase = WEAPON_UPDATE_ACTIVE;
            controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
            racer->weaponFireEvent = 0;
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
            controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
            racer->weaponFireEvent = 0;
        }
        controller->tipHingeAngle =
            (f32)((f64)controller->tipHingeAngle + g_dOpposingActiveTipStep);
        if ((f64)controller->tipHingeAngle >= g_dOpposingActiveTipLimit) {
            controller->tipHingeAngle = 0;
            controller->secondaryTipHingeAngle += g_flOpposingDeploySecondaryStep;
            if (controller->secondaryTipHingeAngle > g_flOpposingDeploySecondaryLimit) {
                controller->secondaryTipHingeAngle = 0;
            }
        }
        break;
    case WEAPON_UPDATE_SPINNING:
        racer->weaponActivityFrames = WEAPON_UPDATE_ACTIVITY_FRAMES;
        controller->baseHingeAngle =
            (f32)((f64)controller->baseHingeAngle + g_dSpinningActiveYawStep);
        if (--controller->transitionWeight == 0) {
            if (controller->soundEffectHandle >= 0) {
                ClearSoundEffectUserData(controller->soundEffectHandle);
                controller->soundEffectHandle = -1;
            }
            controller->phase = WEAPON_UPDATE_ACTIVE;
            controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
            racer->weaponFireEvent = 0;
        }
        break;
    case WEAPON_UPDATE_CLOAKING:
        racer->weaponActivityFrames = WEAPON_UPDATE_ACTIVITY_FRAMES;
        if (controller->transitionWeight < WEAPON_UPDATE_CLOAK_FADE_FRAMES) {
            racer->transparency -= WEAPON_UPDATE_CLOAK_OPACITY_STEP;
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle - g_dCloakFadeOutTipStep);
            if (racer->transparency < 0) {
                racer->transparency = 0;
                controller->tipHingeAngle = g_flCloakFadeOutTipReset;
            }
        } else if (racer->transparency < WEAPON_UPDATE_CLOAK_MAXIMUM) {
            racer->transparency += WEAPON_UPDATE_CLOAK_OPACITY_STEP;
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + g_dCloakFadeInTipStep);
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
            (f32)((f64)controller->secondaryTipHingeAngle + g_dCloakActiveSecondaryStep);
        break;
    case WEAPON_UPDATE_SPEED_SIPHON:
        racer->weaponActivityFrames = WEAPON_UPDATE_ACTIVITY_FRAMES;
        controller->effect.aimed.direction[0] =
            InterpolateFloatWith4096Weight(controller->effect.aimed.direction[0],
                                           controller->effect.aimed.targetDirection[0],
                                           g_flSpeedSiphonDirectionInterpolationWeight);
        controller->effect.aimed.direction[1] =
            InterpolateFloatWith4096Weight(controller->effect.aimed.direction[1],
                                           controller->effect.aimed.targetDirection[1],
                                           g_flSpeedSiphonDirectionInterpolationWeight);
        controller->effect.aimed.direction[2] =
            InterpolateFloatWith4096Weight(controller->effect.aimed.direction[2],
                                           controller->effect.aimed.targetDirection[2],
                                           g_flSpeedSiphonDirectionInterpolationWeight);
        break;
    case WEAPON_UPDATE_ACTIVE:
        racer->weaponActiveFrames += WEAPON_UPDATE_ACTIVE_FRAME_STEP;
        switch (controller->weaponType) {
        case 0:
        case 30:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + g_dLargeMountReleaseYawStep);
            if ((f64)controller->tipHingeAngle < g_dLargeMountReleaseTipLimit) {
                controller->tipHingeAngle =
                    (f32)((f64)controller->tipHingeAngle + g_dLargeMountReleaseTipStep);
            } else {
                controller->tipHingeAngle = g_flLargeMountReleaseFinalTip;
                if ((f64)controller->attachmentVerticalOffset > g_dLargeMountReleaseHeightLimit) {
                    controller->attachmentVerticalOffset =
                        (f32)((f64)controller->attachmentVerticalOffset -
                              g_dLargeMountReleaseHeightStep);
                } else {
                    controller->phase = WEAPON_UPDATE_DETACHED;
                    controller->attachmentVerticalOffset = g_flLargeMountReleaseFinalHeight;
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
            if ((f64)controller->baseHingeAngle > g_dFixedMountReleaseAngleLimit) {
                controller->baseHingeAngle =
                    (f32)((f64)controller->baseHingeAngle - g_dFixedMountReleaseAngleStep);
                controller->tipHingeAngle =
                    (f32)((f64)controller->tipHingeAngle - g_dFixedMountReleaseAngleStep);
            } else {
                controller->phase = WEAPON_UPDATE_DETACHED;
                controller->baseHingeAngle = g_flFixedMountReleaseFinalAngle;
                controller->tipHingeAngle = g_flFixedMountReleaseFinalAngle;
            }
            break;
        case 4:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + g_dRisingMountReleaseYawStep);
            controller->tipHingeAngle =
                InterpolateFloatWith4096Weight(controller->tipHingeAngle,
                                               g_flRisingMountReleaseTipTarget,
                                               g_flRisingMountReleaseWeight);
            controller->attachmentVerticalOffset =
                InterpolateFloatWith4096Weight(controller->attachmentVerticalOffset,
                                               g_flRisingMountReleaseHeightTarget,
                                               g_flRisingMountReleaseWeight);
            if ((f64)controller->tipHingeAngle <= g_dRisingMountReleaseTipLimitTest) {
                controller->phase = WEAPON_UPDATE_DETACHED;
                controller->tipHingeAngle = g_flRisingMountReleaseFinalTip;
                controller->attachmentVerticalOffset = g_flRisingMountReleaseFinalHeight;
            }
            break;
        case 22:
        case 23:
        case 24:
        case 25:
            controller->baseHingeAngle =
                InterpolateFloatWith4096Weight(controller->baseHingeAngle,
                                               g_flLauncherReleaseYawTarget,
                                               g_flLauncherReleaseWeight);
            controller->attachmentVerticalOffset =
                InterpolateFloatWith4096Weight(controller->attachmentVerticalOffset,
                                               g_flLauncherReleaseHeightTarget,
                                               g_flLauncherReleaseWeight);
            if ((f64)controller->baseHingeAngle >= g_dLauncherReleaseYawLimitTest) {
                controller->phase = WEAPON_UPDATE_DETACHED;
                controller->baseHingeAngle = g_flLauncherReleaseFinalYaw;
                controller->attachmentVerticalOffset = g_flLauncherReleaseFinalHeight;
            }
            break;
        case 1:
            controller->tipHingeAngle =
                InterpolateFloatWith4096Weight(controller->tipHingeAngle,
                                               g_flRisingReadyReleaseTipTarget,
                                               WEAPON_UPDATE_RISING_RELEASE_TIP_WEIGHT);
            controller->secondaryTipHingeAngle =
                InterpolateFloatWith4096Weight(controller->secondaryTipHingeAngle,
                                               0,
                                               WEAPON_UPDATE_RISING_RELEASE_SECONDARY_WEIGHT);
            controller->transitionWeight += WEAPON_UPDATE_RISING_RELEASE_TRANSITION_STEP;
            controller->attachmentVerticalOffset =
                InterpolateFloatWith4096Weight(g_flRisingReadyReleaseHeightStart,
                                               g_flRisingReadyReleaseHeightEnd,
                                               (f32)controller->transitionWeight);
            if (controller->transitionWeight >= WEAPON_UPDATE_LINEAR_INTERPOLATION_MAXIMUM) {
                controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
                controller->phase = WEAPON_UPDATE_DETACHED;
                controller->attachmentVerticalOffset = g_flRisingReadyReleaseHeightEnd;
            }
            controller->baseHingeAngle += controller->attachmentVerticalOffset;
            break;
        case 32:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + g_dRotatingReleaseYawStep);
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + g_dRotatingReleaseTipStep);
            controller->secondaryTipHingeAngle =
                (f32)((f64)controller->secondaryTipHingeAngle + g_dRotatingReleaseSecondaryStep);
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
                (f32)((f64)controller->tipHingeAngle + g_dOpposingReleaseTipStep);
            if ((f64)controller->tipHingeAngle >= g_dOpposingReleaseTipLimit) {
                controller->tipHingeAngle = 0;
                controller->secondaryTipHingeAngle += g_flOpposingReleaseSecondaryStep;
                if (controller->secondaryTipHingeAngle > g_flOpposingReleaseSecondaryLimit) {
                    controller->secondaryTipHingeAngle = 0;
                }
            }
            break;
        case 3:
            controller->secondaryTipHingeAngle = (f32)((f64)controller->secondaryTipHingeAngle +
                                                       g_dRotatingBeamReleaseSecondaryStep);
            controller->transitionWeight += WEAPON_UPDATE_ROTATING_BEAM_TRANSITION_STEP;
            controller->baseHingeAngle =
                InterpolateFloatWith4096Weight(g_flRotatingBeamReleaseYawStart,
                                               g_flRotatingBeamReleaseYawEnd,
                                               (f32)controller->transitionWeight);
            controller->tipHingeAngle = InterpolateFloatWith4096Weight(
                0, g_flRotatingBeamReleaseTipEnd, (f32)controller->transitionWeight);
            controller->attachmentVerticalOffset =
                InterpolateFloatWith4096Weight(g_flRotatingBeamReleaseHeightStart,
                                               g_flRotatingBeamReleaseHeightEnd,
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
                          g_dRotatingBeamElapsedStep);
                if (controller->effect.rotatingBeam.elapsedFrames >=
                    g_flRotatingBeamReleaseYawEnd) {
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
            if ((f64)controller->tipHingeAngle > g_dAimedReleaseTipLimitTest) {
                controller->tipHingeAngle = g_flAimedReleaseFinalTip;
            }
            controller->secondaryTipHingeAngle =
                (f32)InterpolateIntegersFixed12((s32)controller->secondaryTipHingeAngle,
                                                WEAPON_UPDATE_AIMED_RELEASE_SECONDARY_TARGET,
                                                WEAPON_UPDATE_INTEGER_RELEASE_WEIGHT);
            if ((f64)controller->secondaryTipHingeAngle > g_dAimedReleaseSecondaryLimitTest) {
                controller->phase = WEAPON_UPDATE_DETACHED;
                controller->transitionWeight = WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
                controller->secondaryTipHingeAngle = g_flAimedReleaseFinalSecondary;
            }
            controller->effect.aimed.direction[0] =
                InterpolateFloatWith4096Weight(controller->effect.aimed.direction[0],
                                               racer->weaponAimDirection[0],
                                               g_flAimedReleaseDirectionWeight);
            controller->effect.aimed.direction[1] =
                InterpolateFloatWith4096Weight(controller->effect.aimed.direction[1],
                                               racer->weaponAimDirection[1],
                                               g_flAimedReleaseDirectionWeight);
            controller->effect.aimed.direction[2] =
                InterpolateFloatWith4096Weight(controller->effect.aimed.direction[2],
                                               racer->weaponAimDirection[2],
                                               g_flAimedReleaseDirectionWeight);
            break;
        default:
            controller->phase = WEAPON_UPDATE_DETACHED;
            break;
        }
        if (controller->phase == WEAPON_UPDATE_DETACHED) {
            controller->detachmentVelocity[0] =
                racer->weaponAimDirection[0] * g_flWeaponDetachmentInitialSpeed;
            controller->detachmentVelocity[1] =
                racer->weaponAimDirection[1] * g_flWeaponDetachmentInitialSpeed;
            controller->detachmentVelocity[2] =
                racer->weaponAimDirection[2] * g_flWeaponDetachmentInitialSpeed;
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
                (f32)((f64)controller->baseHingeAngle + g_dRotatingDetachedYawStep);
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + g_dRotatingDetachedTipStep);
            controller->secondaryTipHingeAngle =
                (f32)((f64)controller->secondaryTipHingeAngle + g_dRotatingDetachedSecondaryStep);
            break;
        case 26:
        case 27:
            controller->tipHingeAngle =
                (f32)((f64)controller->tipHingeAngle + g_dOpposingDetachedTipStep);
            if ((f64)controller->tipHingeAngle >= g_dOpposingDetachedTipLimit) {
                controller->tipHingeAngle = 0;
                controller->secondaryTipHingeAngle += g_flOpposingDetachedSecondaryStep;
                if (controller->secondaryTipHingeAngle > g_flOpposingDetachedSecondaryLimit) {
                    controller->secondaryTipHingeAngle = 0;
                }
            }
            break;
        case 2:
        case 4:
            controller->baseHingeAngle =
                (f32)((f64)controller->baseHingeAngle + g_dSpinningDetachedYawStep);
            break;
        case 33:
            controller->baseHingeAngle += controller->tipHingeAngle;
            break;
        case 3:
            controller->secondaryTipHingeAngle = (f32)((f64)controller->secondaryTipHingeAngle +
                                                       g_dRotatingBeamDetachedSecondaryStep);
            break;
        case 29:
            controller->baseHingeAngle =
                InterpolateFloatWith4096Weight(g_flAnimatedDetachedAngleStart,
                                               g_flAnimatedDetachedYawEnd,
                                               (f32)(controller->transitionWeight >> 3));
            controller->tipHingeAngle =
                InterpolateFloatWith4096Weight(g_flAnimatedDetachedAngleStart,
                                               g_flAnimatedDetachedTipEnd,
                                               (f32)(controller->transitionWeight >> 3));
            break;
        case 28:
            controller->effect.aimed.direction[0] =
                InterpolateFloatWith4096Weight(controller->effect.aimed.direction[0],
                                               racer->weaponAimDirection[0],
                                               g_flAimedDetachedDirectionWeight);
            controller->effect.aimed.direction[1] =
                InterpolateFloatWith4096Weight(controller->effect.aimed.direction[1],
                                               racer->weaponAimDirection[1],
                                               g_flAimedDetachedDirectionWeight);
            controller->effect.aimed.direction[2] =
                InterpolateFloatWith4096Weight(controller->effect.aimed.direction[2],
                                               racer->weaponAimDirection[2],
                                               g_flAimedDetachedDirectionWeight);
            break;
        }
        controller->unrecoveredAttachmentWeight =
            (f32)((f64)controller->unrecoveredAttachmentWeight - g_dWeaponDetachedUpWeightStep);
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
            racer->gravity.acceleration[0] * g_flWeaponDetachedGravityScale;
        controller->detachmentVelocity[1] -=
            racer->gravity.acceleration[1] * g_flWeaponDetachedGravityScale;
        controller->detachmentVelocity[2] -=
            racer->gravity.acceleration[2] * g_flWeaponDetachedGravityScale;
        break;
    }
    target[0] = -racer->gravity.acceleration[0];
    target[1] = -racer->gravity.acceleration[1];
    target[2] = -racer->gravity.acceleration[2];
    NormalizeVectorComponentsUnchecked(&target[0], &target[1], &target[2]);
    target[0] = (f32)((f64)(target[0] - racer->upVector[0]) * g_dWeaponUpDirectionBlend +
                      (f64)racer->upVector[0]);
    target[1] = (f32)((f64)(target[1] - racer->upVector[1]) * g_dWeaponUpDirectionBlend +
                      (f64)racer->upVector[1]);
    target[2] = (f32)((f64)(target[2] - racer->upVector[2]) * g_dWeaponUpDirectionBlend +
                      (f64)racer->upVector[2]);
    controller->upVector[0] = InterpolateFloatWith4096Weight(
        controller->upVector[0], target[0], g_flWeaponUpInterpolationWeight);
    controller->upVector[1] = InterpolateFloatWith4096Weight(
        controller->upVector[1], target[1], g_flWeaponUpInterpolationWeight);
    controller->upVector[2] = InterpolateFloatWith4096Weight(
        controller->upVector[2], target[2], g_flWeaponUpInterpolationWeight);
    if (controller->phase != WEAPON_UPDATE_IDLE) {
        addedWeight = g_flWeaponOffsetInterpolationWeight;
        addedForward = 0;
        switch (controller->weaponType) {
        case 0:
        case 30:
            addedUp = g_flLargeMountAddedUp;
            addedForward = g_flLargeMountAddedForward;
            break;
        case 1:
        case 2:
        case 3:
        case 31:
        case 32:
            addedUp = g_flCompactMountAddedUp;
            addedForward = g_flCompactMountAddedForward;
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
            addedUp = g_flStandardMountAddedUp;
            break;
        case 27:
            addedUp = g_flOpposingMountAddedUp;
            break;
        case 4:
            addedUp = (f32)((f64)controller->attachmentVerticalOffset + g_dRisingMountAddedUp);
            break;
        case 22:
        case 23:
        case 24:
        case 25:
            addedUp = (f32)((f64)controller->attachmentVerticalOffset + g_dLauncherAddedUp);
            addedForward = g_flLauncherAddedForward;
            break;
        case 29:
            addedUp = g_flAnimatedMountAddedUp;
            addedForward = g_flAnimatedMountAddedForward;
            break;
        default:
            addedWeight = 0;
            addedUp = 0;
            break;
        }
        target[0] = racer->upVector[0] * addedUp - racer->weaponAimDirection[0] * addedForward;
        target[1] = racer->upVector[1] * addedUp - racer->weaponAimDirection[1] * addedForward;
        target[2] = racer->upVector[2] * addedUp - racer->weaponAimDirection[2] * addedForward;
        controller->addedOffset[0] =
            InterpolateFloatWith4096Weight(controller->addedOffset[0], target[0], addedWeight);
        controller->addedOffset[1] =
            InterpolateFloatWith4096Weight(controller->addedOffset[1], target[1], addedWeight);
        controller->addedOffset[2] =
            InterpolateFloatWith4096Weight(controller->addedOffset[2], target[2], addedWeight);
    }
}
