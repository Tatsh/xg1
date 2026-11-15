#ifndef XG1_WEAPONUPDATE_DRAFT_H
#define XG1_WEAPONUPDATE_DRAFT_H

#include "common/interpolate.h"
#include "gu.h"
#include "memory.h"
#include "racerphysics.h"
#include "random.h"
#include "sound.h"
#include "weaponrender_types.h"

typedef struct {
    f32 position[3];
    u8 unknown[0x24];                 /* +0xc */
    Mtx cameraOrientation;            /* +0x30 */
    u8 unrecoveredRenderState[0x180]; /* +0x70 */
    RacerPhysicsModelCandidate *pModelRoot;
    u8 unrecoveredModelState[0x64]; /* +0x1f4 */
    f32 velocity[3];                /* +0x258 */
    f32 previousVelocity[3];        /* +0x264 */
    f32 chassisEndpoints[2][3];
    f32 secondaryChassisPoints[2][3];   /* +0x288 */
    f32 secondaryPointVelocities[2][3]; /* +0x2a0 */
    f32 upVector[3];
    f32 upVectorOffset[3];   /* +0x2c4 */
    f32 forwardDirection[3]; /* +0x2d0 */
    f32 lateralDirection[3];
    u8 unrecoveredSteeringState[4]; /* +0x2e8 */
    f32 collisionExtent;            /* +0x2ec */
    f32 unrecoveredSizeState[3];    /*!< Reset-only floats at 0x2f0; meaning unfinished. */
    f32 forwardSpeed;               /* +0x2fc */
    RacerPhysicsVehicleParametersCandidate *vehicleParameters; /* +0x300 */
    RacerMovementContactCandidate rearTrackContact;            /* +0x304 */
    RacerMovementContactCandidate frontTrackContact;           /* +0x324 */
    s32 unrecoveredSecondProbeState[1]; /*!< Reset-only word at 0x344; semantics unfinished. */
    PairedLightingState lighting;       /* +0x348 */
    GravityVectorCandidate gravity;     /* +0x448 */
    u8 unrecoveredGravityState[8];      /* +0x458 */
    s32 cameraMode;                     /* +0x460 */
    s32 lastLapStartTick;               /* +0x464 */
    s32 lapCrossingBalance;             /* +0x468 */
    s32 lastLapTicks;                   /* +0x46c */
    s32 lapTicks[5];       /*!< Five lap durations in ticks, or -1 before timing, at 0x470. */
    s32 score;             /* +0x484 */
    u32 raceEventFlags;    /* +0x488 */
    s32 lastScoreDropTick; /*!< Tick of the last successful dropped-score allocation, at 0x48c. */
    s32 overtakeCount;     /* +0x490 */
    f32 boostStrength;     /* +0x494 */
    s32 availableBoostCharges; /* +0x498 */
    s32 boostTimerCount;       /* +0x49c */
    s16 boostTimers[6];        /* +0x4a0 */
    s32 inputEffectFrames;     /* +0x4ac */
    s32 impactPending;         /* +0x4b0 */
    f32 impactDirection[3];    /* +0x4b4 */
    s32 activeFieldMode;       /* +0x4c0 */
    f32 health;                /* +0x4c4 */
    s32 primaryWeaponType;
    f32 weaponEnergy;
    f32 primaryWeaponCooldown;
    s32 primaryWeaponBarrelSide;
    s32 nWeaponCode;
    s32 remainingWeaponShots;       /* +0x4dc */
    f32 unrecoveredWeaponParameter; /* +0x4e0 */
    f32 weaponAimDirection[3];
    s32 nPendingWeapon;
    s32 weaponFireEvent;
    f32 weaponMountPositions[RACER_WEAPON_MOUNT_COUNT][3];
    RacerWeaponControllerCandidate *weaponController;      /* +0x534 */
    RacerTriangleParticleEmitter *particleEmitter;         /* +0x538 */
    f32 frameDisplacement[3];                              /* +0x53c */
    RacerTrackProbeCandidate trackProbe;                   /* +0x548 */
    s32 finishState;                                       /* +0x604 */
    s32 finishPosition;                                    /* +0x608 */
    s32 finishLapTicks;                                    /* +0x60c */
    s32 cachedHudSpeed;                                    /* +0x610 */
    s32 cachedHudHealth;                                   /* +0x614 */
    RacerMovementContactCandidate cachedFrontTrackContact; /* +0x618 */
    RacerMovementContactCandidate cachedRearTrackContact;  /* +0x638 */
    s32 frontContactFrames;                                /* +0x658 */
    s32 rearContactFrames;                                 /* +0x65c */
    s32 storedPortalProgress;                              /* +0x660 */
    s32 requestedWeaponSoundCode;           /*!< Requested weapon sound code, or -1, at 0x664. */
    s32 sustainedWeaponSoundCode;           /*!< Queued sustained sound code, or -1, at 0x668. */
    s32 lastRateLimitedSoundTick;           /* +0x66c */
    s32 nearbyPickupCount;                  /* +0x670 */
    f32 nearbyPickupDistances[4];           /* +0x674 */
    TrackPickupCandidate *nearbyPickups[4]; /* +0x684 */
    f32 lastFrontProbePosition[3];          /* +0x694 */
    f32 lastRearProbePosition[3];           /* +0x6a0 */
    f32 screenFlashIntensity;
    f32 screenFlashDelayFrames;
    u8 screenFlashColor[4];
    f32 steeringDisruption; /* +0x6b8 */
    s32 transparency;
    s32 aiWeaponCooldownFrames;    /* +0x6c0 */
    s32 soundRacerIndex;           /* +0x6c4 */
    s32 velocityInitialized;       /* +0x6c8 */
    RacerCameraState *camera;      /* +0x6cc */
    s32 finishMovementFlag;        /* +0x6d0 */
    s32 racerContactFlag;          /* +0x6d4 */
    s32 recoveryPortalFlag;        /* +0x6d8 */
    s32 unrecoveredControlTail[1]; /*!< Reset-only word at 0x6dc; meaning unfinished. */
    f32 travelPhase;               /* +0x6e0 */
    f32 travelPhaseStep;           /* +0x6e4 */
    f32 modelHeightOffset[3];      /* +0x6e8 */
    s32 aiWeaponDelayFrames;       /* +0x6f4 */
    s32 controlMode;               /* +0x6f8 */
    u8 unrecoveredFinishState[8];  /* +0x6fc */
    f32 damageScale; /*!< Incoming damage multiplier at 0x704, applied before health subtraction. */
    f32 primaryWeaponEnergyScale;                       /* +0x708 */
    f32 chaseLongitudinalCorrection;                    /* +0x70c */
    f32 chaseLateralCorrection;                         /* +0x710 */
    s16 effectsInitialized;                             /* +0x714 */
    u8 unrecoveredChaseControlTail[2];                  /* +0x716 */
    s32 recoveryState;                                  /* +0x718 */
    struct SixRacerChaseFormationState *chaseFormation; /* +0x71c */
    s32 chaseMemberIndex;                               /* +0x720 */
    CameraFacingSceneBillboard *raceMarkerBillboard;    /* +0x724 */
    s32 recordNotificationFrames;                       /* +0x728 */
    s32 lapNotificationFrames;                          /* +0x72c */
    f32 finishDriftDirection[3];                        /* +0x730 */
    f32 finishTurnAxis[3];                              /* +0x73c */
    f32 finishDriftSpeed;                               /* +0x748 */
    s32 finishDriftFrames;                              /* +0x74c */
    s32 finishMotionFlag;                               /* +0x750 */
    s32 lastProjectileLaunchTick;                       /* +0x754 */
    s32 lastHitTick;                                    /* +0x758 */
    s32 impactFlashFrames;                              /* +0x75c */
    s32 weaponActiveFrames;                             /* +0x760 */
    s32 weaponActivityFrames;                           /* +0x764 */
    s32 aiPrimaryFireDecisionFrames;                    /* +0x768 */
    s32 aiPrimaryFireEnabled;                           /* +0x76c */
} WeaponUpdateRacerCandidate;

typedef union {
    struct {
        u8 unrecoveredControl[0x2c]; /* +0x310 */
        f32 direction[3];
        f32 targetDirection[3];
    } aimed;
    struct {
        u8 unrecoveredControl[0x24]; /* +0x310 */
        f32 elapsedFrames;
    } rotatingBeam;
    struct {
        f32 lengthScale[2];
        u8 unrecoveredBeamControl[0x14]; /* +0x318 */
        f32 impactFlashState[2];
        u8 unrecoveredImpactTiming[8]; /* +0x334 */
        f32 endPositions[2][3];
    } beam;
    struct {
        f32 coverOffsets[2];
        s16 slotStates[10];
        f32 retractionOffsets[2];
        f32 unrecoveredEmissionFrames[2]; /* +0x334 */
    } launcher;
} WeaponUpdateEffectCandidate;

typedef struct {
    RenderableSceneObjectCandidate renderable;
    PairedLightingState lighting;
    WeaponUpdateRacerCandidate *racer;
    f32 deploymentOffset[3];
    f32 upVector[3];
    f32 addedOffset[3];
    f32 detachmentVelocity[3];
    s32 activeMountMask;
    s32 phase;
    s32 weaponType;
    s32 transitionWeight;
    f32 motionOscillation;
    u32 motionOscillationAngle;
    f32 baseHingeAngle;
    f32 tipHingeAngle;
    f32 secondaryTipHingeAngle;
    s32 updateHingeMatrices;
    f32 attachmentVerticalOffset;
    f32 unrecoveredAttachmentWeight; /* +0x188 */
    WeaponMountConfiguration *mountConfiguration;
    f32 matrices[5][4][4];
    LookAt reflections[2];
    WeaponUpdateEffectCandidate effect;
    s32 soundEffectHandle;
    u8 unrecoveredTail[8]; /* +0x358 */
} WeaponUpdateControllerCandidate;

typedef struct {
    Gfx *displayList;
    s32 shotCount;
    s32 unrecoveredWeaponParameter;
} WeaponActivationConfigurationCandidate;

/** Maintain a tracked-source sound through the spatial lifecycle helper.
 * A null source supplies null position and velocity and nearest-listener selection.
 * The helper keeps the request alive when it becomes inaudible.
 * @param event Sound callback event.
 * @param slot Writable sound slot.
 * @param userData1 Optional pointer to a tracked source with a snapshot-compatible prefix.
 * @param userData2 Unused callback payload.
 * @return Lifecycle result, including stop requests unrelated to audibility.
 * @ghidraAddress USA: 0x8005a8e8
 */
SoundEffectSlotCallback HandleTrackedSourceSpatialSound;
/** Maintain an audible tracked-source sound through the spatial lifecycle helper.
 * @param event Sound callback event.
 * @param slot Writable sound slot.
 * @param userData1 Optional pointer to a tracked source with snapshot-compatible prefix.
 * @param userData2 Unused callback payload.
 * @return Lifecycle result, including stop requests.
 * @ghidraAddress USA: 0x8005a95c
 */
SoundEffectSlotCallback HandleAudibleTrackedSourceSound;
/** Allocate and initialise a racer-owned speed-siphon beam effect.
 * Copy the second chassis endpoint and weapon aim direction into the effect, install its
 * update and render callbacks, and start its lifetime and target-acquisition grace.
 * A failed combat-pool allocation leaves the racer unchanged.
 * @param racer Readable owner whose weapon code selects the combat-effect pool kind.
 * @pre The racer supplies a complete weapon and chassis state; the combat pool is initialised.
 * @ghidraAddress USA: 0x800fd888
 */
void CreateRacerSpeedSiphonBeam(WeaponUpdateRacerCandidate *racer);
/** @ghidraAddress USA: 0x80056b40 */
s32 InterpolateIntegersFixed12(s32 first, s32 second, s32 weight);
/** Spacing in local up-axis units between the two weapon mount positions.
 * @ghidraAddress USA: 0x8009dc10
 */
extern const f64 g_dVerticallySeparatedWeaponMountSpacing;

/** Update the two vertically separated world-space weapon mount positions.
 * Rebase the controller on the rear chassis endpoint, orient the local up vector along the
 * chassis, then transform the attachment height and that height plus the stored mount spacing.
 * @param controller Writable weapon controller with racer and attachment state initialised.
 * @ghidraAddress USA: 0x800d1ac8
 */
void UpdateVerticallySeparatedWeaponMounts(WeaponUpdateControllerCandidate *controller);
/**
 * Allocate a ballistic projectile and initialise its movement, trail, and attached flare.
 * Allocation failure returns without modifying the racer or either input vector.
 * @param racer Readable racer with initialised chassis, gravity, movement, and track state.
 * @param origin Readable world-space launch origin with three floating-point components.
 * @param offset Readable model-space launch offset with three floating-point components.
 * @param angle Hinge angle supplied by the caller, ignored in favour of a fixed -75 degrees.
 * @pre Vectors and racer do not overlap the allocated effect slot. Matrix, random, combat-effect,
 * and reusable flare services are initialised. Normalisation inputs are finite and nonzero.
 * @ghidraAddress USA: 0x800d1c48
 */
void CreateBallisticRacerProjectile(WeaponUpdateRacerCandidate *racer,
                                    f32 origin[3],
                                    f32 offset[3],
                                    f32 angle);
/** Resolve a track collision segment against the active level's grid.
 * @param start Readable first three-component world position.
 * @param end Writable second three-component world position adjusted by the grid query.
 * @param normal Writable sum of contact normals from the query.
 * @return Bitwise OR of grid collision results, zero when no hit is reported.
 * @pre The active level and its relocated data root are initialized; the vectors satisfy
 * ResolveSegmentThroughTrackCollisionGrid's storage and geometry requirements.
 * @ghidraAddress USA: 0x800b16f0
 */
s32 ResolveCurrentTrackSegmentCollision(f32 start[3], f32 end[3], f32 normal[3]);

enum { WEAPON_PICKUP_CONFIGURATION_COUNT = 56 };
/** @ghidraAddress USA: 0x80106b04 */
extern WeaponActivationConfigurationCandidate
    g_adWeaponActivationConfigurations[WEAPON_PICKUP_CONFIGURATION_COUNT];

/** @ghidraAddress USA: 0x8009cecc */
extern const f32 g_flWeaponDeployUpOffset;
/** @ghidraAddress USA: 0x8009ced0 */
extern const f32 g_flWeaponDeployForwardOffset;
/** @ghidraAddress USA: 0x8009ced4 */
extern const f32 g_flWeaponDeployInitialUpWeight;
/** @ghidraAddress USA: 0x8009cf60 */
extern const f32 g_flLauncherInitialYaw;
/** @ghidraAddress USA: 0x8009cf64 */
extern const f32 g_flLauncherInitialTip;
/** @ghidraAddress USA: 0x8009cf68 */
extern const f32 g_flLauncherInitialHeight;
/** @ghidraAddress USA: 0x8009cf6c */
extern const f32 g_flLauncherInitialRetractionOffset;
/** @ghidraAddress USA: 0x8009cf70 */
extern const f32 g_flArticulatedInitialYaw;
/** @ghidraAddress USA: 0x8009cf74 */
extern const f32 g_flArticulatedInitialTip;
/** @ghidraAddress USA: 0x8009cf78 */
extern const f32 g_flSingleHingeInitialYaw;
/** @ghidraAddress USA: 0x8009cf7c */
extern const f32 g_flOpposingInitialYaw;
/** @ghidraAddress USA: 0x8009cf80 */
extern const f32 g_flOpposingInitialTip;
/** @ghidraAddress USA: 0x8009cf84 */
extern const f32 g_flFixedHingeInitialAngle;
/** @ghidraAddress USA: 0x8009cf88 */
extern const f32 g_flRisingMountInitialHeight;
/** @ghidraAddress USA: 0x8009cf8c */
extern const f32 g_flRisingMountInitialTip;
/** @ghidraAddress USA: 0x8009cf90 */
extern const f32 g_flAimedInitialTip;
/** @ghidraAddress USA: 0x8009cf94 */
extern const f32 g_flAimedInitialSecondaryTip;
/** @ghidraAddress USA: 0x8009cf98 */
extern const f32 g_flAimedInitialHeight;
/** @ghidraAddress USA: 0x8009cf9c */
extern const f32 g_flCoupledHingeInitialTip;
/** @ghidraAddress USA: 0x8009cfa0 */
extern const f32 g_flRetractingInitialYaw;
/** @ghidraAddress USA: 0x8009cfa4 */
extern const f32 g_flRetractingInitialHeight;
/** @ghidraAddress USA: 0x8009cfa8 */
extern const f64 g_dWeaponDeployUpWeightStep;
/** @ghidraAddress USA: 0x8009cfb0 */
extern const f64 g_dWeaponDeployUpWeightMaximumTest;
/** @ghidraAddress USA: 0x8009cfb8 */
extern const f32 g_flWeaponDeployUpWeightMaximum;
/** @ghidraAddress USA: 0x8009d0d0 */
extern const f64 g_dAimedDeployYawStep;
/** @ghidraAddress USA: 0x8009d0d8 */
extern const f64 g_dRotatingDeployYawStep;
/** @ghidraAddress USA: 0x8009d0e0 */
extern const f64 g_dRotatingDeployTipStep;
/** @ghidraAddress USA: 0x8009d0e8 */
extern const f64 g_dRotatingDeploySecondaryStep;
/** @ghidraAddress USA: 0x8009d0f0 */
extern const f64 g_dOpposingDeployTipStep;
/** @ghidraAddress USA: 0x8009d0f8 */
extern const f64 g_dOpposingDeployTipLimit;
/** @ghidraAddress USA: 0x8009d100 */
extern const f64 g_dRetractingDeploySecondaryStep;
/** @ghidraAddress USA: 0x8009d108 */
extern const f32 g_flRisingDeployAngleStart;
/** @ghidraAddress USA: 0x8009d10c */
extern const f32 g_flRisingDeployYawTarget;
/** @ghidraAddress USA: 0x8009d110 */
extern const f32 g_flRisingDeployTipTarget;
/** @ghidraAddress USA: 0x8009d118 */
extern const f64 g_dWeaponRetractUpWeightStep;
/** @ghidraAddress USA: 0x8009d120 */
extern const f64 g_dWeaponRetractUpWeightMinimumTest;
/** @ghidraAddress USA: 0x8009d128 */
extern const f32 g_flWeaponRetractUpWeightMinimum;
/** @ghidraAddress USA: 0x8009d148 */
extern const f64 g_dSerialHingeRetractionStep;
/** @ghidraAddress USA: 0x8009d150 */
extern const f64 g_dSerialHingeRetractionLimit;
/** @ghidraAddress USA: 0x8009d158 */
extern const f64 g_dSerialTipRetractionStep;
/** @ghidraAddress USA: 0x8009d160 */
extern const f32 g_flSerialHingeRetractionLimit;
/** @ghidraAddress USA: 0x8009d168 */
extern const f64 g_dRisingRetractionYawStep;
/** @ghidraAddress USA: 0x8009d170 */
extern const f32 g_flRisingRetractionWeight;
/** @ghidraAddress USA: 0x8009d174 */
extern const f32 g_flRisingRetractionTipTarget;
/** @ghidraAddress USA: 0x8009d178 */
extern const f32 g_flRisingRetractionHeightTarget;
/** @ghidraAddress USA: 0x8009d17c */
extern const f32 g_flOpposingRetractionWeight;
/** @ghidraAddress USA: 0x8009d180 */
extern const f32 g_flOpposingRetractionYawTarget;
/** @ghidraAddress USA: 0x8009d184 */
extern const f32 g_flOpposingRetractionHeightTarget;
/** @ghidraAddress USA: 0x8009d188 */
extern const f64 g_dOpposingRetractionYawLimitTest;
/** @ghidraAddress USA: 0x8009d190 */
extern const f32 g_flOpposingRetractionYawLimit;
/** @ghidraAddress USA: 0x8009d194 */
extern const f32 g_flSingleHingeRetractionYawTarget;
/** @ghidraAddress USA: 0x8009d198 */
extern const f64 g_dSingleHingeRetractionYawLimitTest;
/** @ghidraAddress USA: 0x8009d1a0 */
extern const f32 g_flSingleHingeRetractionYawLimit;
/** @ghidraAddress USA: 0x8009d1a8 */
extern const f64 g_dSingleHingeRetractionTipStep;
/** @ghidraAddress USA: 0x8009d1b0 */
extern const f64 g_dSingleHingeRetractionTipReset;
/** @ghidraAddress USA: 0x8009d1b8 */
extern const f64 g_dSingleHingeRetractionSecondaryLimit;
/** @ghidraAddress USA: 0x8009d1c0 */
extern const f32 g_flAimedRetractionWeight;
/** @ghidraAddress USA: 0x8009d1c4 */
extern const f32 g_flAimedRetractionTipTarget;
/** @ghidraAddress USA: 0x8009d1c8 */
extern const f64 g_dAimedRetractionTipLimitTest;
/** @ghidraAddress USA: 0x8009d1d0 */
extern const f32 g_flAimedRetractionTipLimit;
/** @ghidraAddress USA: 0x8009d1d4 */
extern const f32 g_flAimedRetractionSecondaryTarget;
/** @ghidraAddress USA: 0x8009d1d8 */
extern const f64 g_dAimedRetractionSecondaryLimitTest;
/** @ghidraAddress USA: 0x8009d1e0 */
extern const f32 g_flAimedRetractionFinalTip;
/** @ghidraAddress USA: 0x8009d1e4 */
extern const f32 g_flAimedRetractionFinalSecondary;
/** @ghidraAddress USA: 0x8009d348 */
extern const f64 g_dSpinningMountDeployYawStep;
/** @ghidraAddress USA: 0x8009d350 */
extern const f32 g_flSpinningMountYawPeriod;
/** @ghidraAddress USA: 0x8009d398 */
extern const f64 g_dSimpleMountYawStep;
/** @ghidraAddress USA: 0x8009d7e0 */
extern const f64 g_dWeaponUpDirectionBlend;
/** @ghidraAddress USA: 0x8009d7e8 */
extern const f32 g_flWeaponUpInterpolationWeight;
/** @ghidraAddress USA: 0x8009d7ec */
extern const f32 g_flWeaponOffsetInterpolationWeight;
/** @ghidraAddress USA: 0x8009d878 */
extern const f32 g_flLargeMountAddedUp;
/** @ghidraAddress USA: 0x8009d87c */
extern const f32 g_flLargeMountAddedForward;
/** @ghidraAddress USA: 0x8009d880 */
extern const f32 g_flCompactMountAddedUp;
/** @ghidraAddress USA: 0x8009d884 */
extern const f32 g_flCompactMountAddedForward;
/** @ghidraAddress USA: 0x8009d888 */
extern const f32 g_flStandardMountAddedUp;
/** @ghidraAddress USA: 0x8009d88c */
extern const f32 g_flOpposingMountAddedUp;
/** @ghidraAddress USA: 0x8009d890 */
extern const f64 g_dRisingMountAddedUp;
/** @ghidraAddress USA: 0x8009d898 */
extern const f64 g_dLauncherAddedUp;
/** @ghidraAddress USA: 0x8009d8a0 */
extern const f32 g_flLauncherAddedForward;
/** @ghidraAddress USA: 0x8009d8a4 */
extern const f32 g_flAnimatedMountAddedUp;
/** @ghidraAddress USA: 0x8009d8a8 */
extern const f32 g_flAnimatedMountAddedForward;

/** @ghidraAddress USA: 0x8009d510 */
extern const f32 g_flOpposingDeploySecondaryStep;
/** @ghidraAddress USA: 0x8009d514 */
extern const f32 g_flOpposingDeploySecondaryLimit;

/** @ghidraAddress USA: 0x8009d1e8 */
extern const f64 g_dWeaponReadyUpWeightStep;
/** @ghidraAddress USA: 0x8009d1f0 */
extern const f64 g_dWeaponReadyUpWeightMinimumTest;
/** @ghidraAddress USA: 0x8009d1f8 */
extern const f32 g_flWeaponReadyUpWeightMinimum;
/** @ghidraAddress USA: 0x8009d2ac */
extern const f32 g_flWeaponOscillationSpeedLimit;
/** @ghidraAddress USA: 0x8009d2b0 */
extern const f64 g_dWeaponOscillationSpeedScale;
/** @ghidraAddress USA: 0x8009d2b8 */
extern const f64 g_dWeaponOscillationSineScale;
/** @ghidraAddress USA: 0x8009d358 */
extern const f64 g_dRisingReadyHeightStep;
/** @ghidraAddress USA: 0x8009d360 */
extern const f64 g_dRisingReadyHeightLimitTest;
/** @ghidraAddress USA: 0x8009d368 */
extern const f32 g_flRisingReadyHeightReset;
/** @ghidraAddress USA: 0x8009d370 */
extern const f64 g_dRotatingReadyYawStep;
/** @ghidraAddress USA: 0x8009d378 */
extern const f64 g_dRotatingReadyTipStep;
/** @ghidraAddress USA: 0x8009d380 */
extern const f64 g_dRotatingReadySecondaryStep;
/** @ghidraAddress USA: 0x8009d388 */
extern const f64 g_dOpposingReadyTipStep;
/** @ghidraAddress USA: 0x8009d390 */
extern const f64 g_dOpposingReadyTipLimit;
/** @ghidraAddress USA: 0x8009d3a0 */
extern const f64 g_dRetractingReadySecondaryStep;
/** @ghidraAddress USA: 0x8009d500 */
extern const f64 g_dOpposingActiveTipStep;
/** @ghidraAddress USA: 0x8009d508 */
extern const f64 g_dOpposingActiveTipLimit;
/** @ghidraAddress USA: 0x8009d518 */
extern const f64 g_dSpinningActiveYawStep;
/** @ghidraAddress USA: 0x8009d520 */
extern const f64 g_dCloakFadeOutTipStep;
/** @ghidraAddress USA: 0x8009d528 */
extern const f32 g_flCloakFadeOutTipReset;
/** @ghidraAddress USA: 0x8009d530 */
extern const f64 g_dCloakFadeInTipStep;
/** @ghidraAddress USA: 0x8009d538 */
extern const f64 g_dCloakActiveSecondaryStep;
/** @ghidraAddress USA: 0x8009d540 */
extern const f32 g_flSpeedSiphonDirectionInterpolationWeight;

/** @ghidraAddress USA: 0x8009d5d0 */
extern const f64 g_dLargeMountReleaseYawStep;
/** @ghidraAddress USA: 0x8009d5d8 */
extern const f64 g_dLargeMountReleaseTipLimit;
/** @ghidraAddress USA: 0x8009d5e0 */
extern const f64 g_dLargeMountReleaseTipStep;
/** @ghidraAddress USA: 0x8009d5e8 */
extern const f64 g_dLargeMountReleaseHeightLimit;
/** @ghidraAddress USA: 0x8009d5f0 */
extern const f32 g_flLargeMountReleaseFinalTip;
/** @ghidraAddress USA: 0x8009d5f8 */
extern const f64 g_dLargeMountReleaseHeightStep;
/** @ghidraAddress USA: 0x8009d600 */
extern const f32 g_flLargeMountReleaseFinalHeight;
/** @ghidraAddress USA: 0x8009d608 */
extern const f64 g_dFixedMountReleaseAngleLimit;
/** @ghidraAddress USA: 0x8009d610 */
extern const f64 g_dFixedMountReleaseAngleStep;
/** @ghidraAddress USA: 0x8009d618 */
extern const f32 g_flFixedMountReleaseFinalAngle;
/** @ghidraAddress USA: 0x8009d620 */
extern const f64 g_dRisingMountReleaseYawStep;
/** @ghidraAddress USA: 0x8009d628 */
extern const f32 g_flRisingMountReleaseWeight;
/** @ghidraAddress USA: 0x8009d62c */
extern const f32 g_flRisingMountReleaseTipTarget;
/** @ghidraAddress USA: 0x8009d630 */
extern const f32 g_flRisingMountReleaseHeightTarget;
/** @ghidraAddress USA: 0x8009d638 */
extern const f64 g_dRisingMountReleaseTipLimitTest;
/** @ghidraAddress USA: 0x8009d640 */
extern const f32 g_flRisingMountReleaseFinalTip;
/** @ghidraAddress USA: 0x8009d644 */
extern const f32 g_flRisingMountReleaseFinalHeight;
/** @ghidraAddress USA: 0x8009d648 */
extern const f32 g_flLauncherReleaseWeight;
/** @ghidraAddress USA: 0x8009d64c */
extern const f32 g_flLauncherReleaseYawTarget;
/** @ghidraAddress USA: 0x8009d650 */
extern const f32 g_flLauncherReleaseHeightTarget;
/** @ghidraAddress USA: 0x8009d658 */
extern const f64 g_dLauncherReleaseYawLimitTest;
/** @ghidraAddress USA: 0x8009d660 */
extern const f32 g_flLauncherReleaseFinalYaw;
/** @ghidraAddress USA: 0x8009d664 */
extern const f32 g_flLauncherReleaseFinalHeight;
/** @ghidraAddress USA: 0x8009d668 */
extern const f32 g_flRisingReadyReleaseTipTarget;
/** @ghidraAddress USA: 0x8009d66c */
extern const f32 g_flRisingReadyReleaseHeightStart;
/** @ghidraAddress USA: 0x8009d670 */
extern const f32 g_flRisingReadyReleaseHeightEnd;
/** @ghidraAddress USA: 0x8009d678 */
extern const f64 g_dRotatingReleaseYawStep;
/** @ghidraAddress USA: 0x8009d680 */
extern const f64 g_dRotatingReleaseTipStep;
/** @ghidraAddress USA: 0x8009d688 */
extern const f64 g_dRotatingReleaseSecondaryStep;
/** @ghidraAddress USA: 0x8009d690 */
extern const f64 g_dOpposingReleaseTipStep;
/** @ghidraAddress USA: 0x8009d698 */
extern const f64 g_dOpposingReleaseTipLimit;
/** @ghidraAddress USA: 0x8009d6a0 */
extern const f32 g_flOpposingReleaseSecondaryStep;
/** @ghidraAddress USA: 0x8009d6a4 */
extern const f32 g_flOpposingReleaseSecondaryLimit;
/** @ghidraAddress USA: 0x8009d6a8 */
extern const f32 g_flRotatingBeamReleaseYawEnd;
/** @ghidraAddress USA: 0x8009d6ac */
extern const f32 g_flRotatingBeamReleaseYawStart;
/** @ghidraAddress USA: 0x8009d6b0 */
extern const f64 g_dRotatingBeamReleaseSecondaryStep;
/** @ghidraAddress USA: 0x8009d6b8 */
extern const f32 g_flRotatingBeamReleaseTipEnd;
/** @ghidraAddress USA: 0x8009d6bc */
extern const f32 g_flRotatingBeamReleaseHeightStart;
/** @ghidraAddress USA: 0x8009d6c0 */
extern const f32 g_flRotatingBeamReleaseHeightEnd;
/** @ghidraAddress USA: 0x8009d6c8 */
extern const f64 g_dRotatingBeamElapsedStep;
/** @ghidraAddress USA: 0x8009d6d0 */
extern const f64 g_dAimedReleaseTipLimitTest;
/** @ghidraAddress USA: 0x8009d6d8 */
extern const f32 g_flAimedReleaseFinalTip;
/** @ghidraAddress USA: 0x8009d6e0 */
extern const f64 g_dAimedReleaseSecondaryLimitTest;
/** @ghidraAddress USA: 0x8009d6e8 */
extern const f32 g_flAimedReleaseFinalSecondary;
/** @ghidraAddress USA: 0x8009d6ec */
extern const f32 g_flAimedReleaseDirectionWeight;
/** @ghidraAddress USA: 0x8009d6f0 */
extern const f32 g_flWeaponDetachmentInitialSpeed;
/** @ghidraAddress USA: 0x8009d780 */
extern const f64 g_dRotatingDetachedYawStep;
/** @ghidraAddress USA: 0x8009d788 */
extern const f64 g_dRotatingDetachedTipStep;
/** @ghidraAddress USA: 0x8009d790 */
extern const f64 g_dRotatingDetachedSecondaryStep;
/** @ghidraAddress USA: 0x8009d798 */
extern const f64 g_dOpposingDetachedTipStep;
/** @ghidraAddress USA: 0x8009d7a0 */
extern const f64 g_dOpposingDetachedTipLimit;
/** @ghidraAddress USA: 0x8009d7a8 */
extern const f32 g_flOpposingDetachedSecondaryStep;
/** @ghidraAddress USA: 0x8009d7ac */
extern const f32 g_flOpposingDetachedSecondaryLimit;
/** @ghidraAddress USA: 0x8009d7b0 */
extern const f64 g_dSpinningDetachedYawStep;
/** @ghidraAddress USA: 0x8009d7b8 */
extern const f64 g_dRotatingBeamDetachedSecondaryStep;
/** @ghidraAddress USA: 0x8009d7c0 */
extern const f32 g_flAnimatedDetachedAngleStart;
/** @ghidraAddress USA: 0x8009d7c4 */
extern const f32 g_flAnimatedDetachedYawEnd;
/** @ghidraAddress USA: 0x8009d7c8 */
extern const f32 g_flAnimatedDetachedTipEnd;
/** @ghidraAddress USA: 0x8009d7cc */
extern const f32 g_flAimedDetachedDirectionWeight;
/** @ghidraAddress USA: 0x8009d7d0 */
extern const f64 g_dWeaponDetachedUpWeightStep;
/** @ghidraAddress USA: 0x8009d7d8 */
extern const f32 g_flWeaponDetachedGravityScale;

/** @ghidraAddress USA: 0x8009d3a8 */
extern const f32 g_flFirstSweepImpactDamage;
/** @ghidraAddress USA: 0x8009d3b0 */
extern const f64 g_dFirstSweepEnergyVelocityScale;
/** @ghidraAddress USA: 0x8009d3b8 */
extern const f64 g_dFirstSweepImpactLengthInset;
/** @ghidraAddress USA: 0x8009d3c0 */
extern const f64 g_dFirstSweepImpactLengthScale;
/** @ghidraAddress USA: 0x8009d3c8 */
extern const f64 g_dFirstSweepImpactWorldScale;
/** @ghidraAddress USA: 0x8009d3d0 */
extern const f32 g_flSecondSweepImpactDamage;
/** @ghidraAddress USA: 0x8009d3d8 */
extern const f64 g_dSecondSweepEnergyVelocityScale;
/** @ghidraAddress USA: 0x8009d3e0 */
extern const f64 g_dSecondSweepImpactLengthInset;
/** @ghidraAddress USA: 0x8009d3e8 */
extern const f64 g_dSecondSweepImpactLengthScale;
/** @ghidraAddress USA: 0x8009d3f0 */
extern const f64 g_dSecondSweepImpactWorldScale;
/** @ghidraAddress USA: 0x8009d3f8 */
extern const f32 g_flSweepLengthGrowthLimit;
/** @ghidraAddress USA: 0x8009d400 */
extern const f64 g_dFirstSweepLengthStep;
/** @ghidraAddress USA: 0x8009d408 */
extern const f64 g_dSecondSweepLengthStep;
/** @ghidraAddress USA: 0x8009d410 */
extern const f64 g_dFirstSweepOriginOffset;
/** @ghidraAddress USA: 0x8009d418 */
extern const f64 g_dFirstSweepWorldLengthScale;
/** @ghidraAddress USA: 0x8009d420 */
extern const f64 g_dFirstSweepRacerHitRangeScale;
/** @ghidraAddress USA: 0x8009d428 */
extern const f64 g_dFirstSweepRacerHitRadius;
/** @ghidraAddress USA: 0x8009d430 */
extern const f32 g_flFirstSweepTrackImpactFlash;
/** @ghidraAddress USA: 0x8009d438 */
extern const f64 g_dFirstSweepTrackLengthScale;
/** @ghidraAddress USA: 0x8009d440 */
extern const f64 g_dSecondSweepOriginOffset;
/** @ghidraAddress USA: 0x8009d448 */
extern const f64 g_dSecondSweepWorldLengthScale;
/** @ghidraAddress USA: 0x8009d450 */
extern const f64 g_dSecondSweepRacerHitRangeScale;
/** @ghidraAddress USA: 0x8009d458 */
extern const f64 g_dSecondSweepRacerHitRadius;
/** @ghidraAddress USA: 0x8009d460 */
extern const f32 g_flSecondSweepTrackImpactFlash;
/** @ghidraAddress USA: 0x8009d468 */
extern const f64 g_dSecondSweepTrackLengthScale;
/** @ghidraAddress USA: 0x8009d470 */
extern const f64 g_dSweepingBeamYawStep;
/** @ghidraAddress USA: 0x8009d478 */
extern const f32 g_flSweepingBeamYawPeriod;
/** @ghidraAddress USA: 0x8009d480 */
extern const f64 g_dLauncherRetractionStep;
/** @ghidraAddress USA: 0x8009d488 */
extern const f64 g_dLauncherHingeAndCoverStep;
/** @ghidraAddress USA: 0x8009d4a8 */
extern const f32 g_flOddLauncherEmissionFrames;
/** @ghidraAddress USA: 0x8009d4ac */
extern const f32 g_flOddLauncherProjectileOffsetX;
/** @ghidraAddress USA: 0x8009d4b0 */
extern const f32 g_flOddLauncherProjectileOffsetY;
/** @ghidraAddress USA: 0x8009d4b4 */
extern const f32 g_flOddLauncherProjectileOffsetZ;
/** @ghidraAddress USA: 0x8009d4b8 */
extern const f32 g_flEvenLauncherEmissionFrames;
/** @ghidraAddress USA: 0x8009d4bc */
extern const f32 g_flEvenLauncherProjectileOffsetX;
/** @ghidraAddress USA: 0x8009d4c0 */
extern const f32 g_flEvenLauncherProjectileOffsetY;
/** @ghidraAddress USA: 0x8009d4c4 */
extern const f32 g_flEvenLauncherProjectileOffsetZ;
/** @ghidraAddress USA: 0x8009d4c8 */
extern const f64 g_dOddLauncherCoverOpenStep;
/** @ghidraAddress USA: 0x8009d4d0 */
extern const f64 g_dOddLauncherCoverOpenLimitTest;
/** @ghidraAddress USA: 0x8009d4d8 */
extern const f32 g_flOddLauncherCoverOpenLimit;
/** @ghidraAddress USA: 0x8009d4e0 */
extern const f64 g_dEvenLauncherCoverOpenStep;
/** @ghidraAddress USA: 0x8009d4e8 */
extern const f64 g_dEvenLauncherCoverOpenLimitTest;
/** @ghidraAddress USA: 0x8009d4f0 */
extern const f32 g_flEvenLauncherCoverOpenLimit;
/** @ghidraAddress USA: 0x8009d4f4 */
extern const f32 g_flOddLauncherRetractionReset;
/** @ghidraAddress USA: 0x8009d4f8 */
extern const f32 g_flEvenLauncherRetractionReset;

enum {
    WEAPON_UPDATE_IDLE,
    WEAPON_UPDATE_DEPLOYING,
    WEAPON_UPDATE_RETRACTING,
    WEAPON_UPDATE_READY,
    WEAPON_UPDATE_ACTIVE,
    WEAPON_UPDATE_DETACHED,
    WEAPON_UPDATE_SWEEPING_BEAM,
    WEAPON_UPDATE_LAUNCHING,
    WEAPON_UPDATE_OPPOSING_PRIMARY,
    WEAPON_UPDATE_OPPOSING_SECONDARY,
    WEAPON_UPDATE_SPINNING,
    WEAPON_UPDATE_CLOAKING,
    WEAPON_UPDATE_SPEED_SIPHON,
    WEAPON_UPDATE_DEPLOY_WEIGHT_STEP = 384,
    WEAPON_UPDATE_DEPLOY_WEIGHT_MAXIMUM = 32767,
    WEAPON_UPDATE_RETRACTION_INTERPOLATION_WEIGHT = 256,
    WEAPON_UPDATE_MOUNT_SLOT_COUNT = 8,
    WEAPON_UPDATE_MOUNT_SLOT_INACTIVE = 5,
    WEAPON_UPDATE_ACTIVITY_FRAMES = 15,
    WEAPON_UPDATE_OSCILLATION_ANGLE_STEP = 455,
    WEAPON_UPDATE_ANGLE_MASK = 65535,
    WEAPON_UPDATE_FULL_TRANSITION_WEIGHT = 32768,
    WEAPON_UPDATE_CLOAK_FADE_FRAMES = 128,
    WEAPON_UPDATE_CLOAK_OPACITY_STEP = 4,
    WEAPON_UPDATE_CLOAK_MAXIMUM = 255,
    WEAPON_UPDATE_LAUNCH_DELAY = 10,
    WEAPON_UPDATE_SWEEP_DURATION = 300,
    WEAPON_UPDATE_OPPOSING_PRIMARY_DURATION = 210,
    WEAPON_UPDATE_OPPOSING_SECONDARY_DURATION = 348,
    WEAPON_UPDATE_SPIN_DURATION = 600,
    WEAPON_UPDATE_CLOAK_DURATION = 600,
    WEAPON_SOUND_SPIN = 22,
    WEAPON_SOUND_SWEEP = 24,
    WEAPON_SOUND_OPPOSING_PRIMARY = 28,
    WEAPON_SOUND_OPPOSING_SECONDARY = 29,
    WEAPON_SOUND_CLOAK = 30,
    WEAPON_SOUND_SPEED_SIPHON = 31,
    WEAPON_UPDATE_ACTIVE_FRAME_STEP = 10,
    WEAPON_UPDATE_RISING_RELEASE_TIP_WEIGHT = 128,
    WEAPON_UPDATE_RISING_RELEASE_SECONDARY_WEIGHT = 512,
    WEAPON_UPDATE_RISING_RELEASE_TRANSITION_STEP = 64,
    WEAPON_UPDATE_ROTATING_BEAM_TRANSITION_STEP = 512,
    WEAPON_UPDATE_LINEAR_INTERPOLATION_MAXIMUM = 4096,
    WEAPON_UPDATE_INTEGER_RELEASE_WEIGHT = 512,
    WEAPON_UPDATE_OPPOSING_RELEASE_YAW_TARGET = -5,
    WEAPON_UPDATE_AIMED_RELEASE_TIP_TARGET = 66,
    WEAPON_UPDATE_AIMED_RELEASE_SECONDARY_TARGET = 132,
    WEAPON_UPDATE_DETACHMENT_WEIGHT_STEP = 512,
    WEAPON_SOUND_DETACHMENT = 13,
    WEAPON_SWEEP_JITTER_RANGE = 10,
    WEAPON_SWEEP_JITTER_OFFSET = 5,
    WEAPON_LAUNCHER_SLOT_QUEUED = 0,
    WEAPON_LAUNCHER_SLOT_WAITING = 1,
    WEAPON_LAUNCHER_SLOT_ADVANCING = 2,
    WEAPON_LAUNCHER_SLOT_OPENING = 3,
    WEAPON_LAUNCHER_SLOT_CLOSING = 4,
    WEAPON_LAUNCHER_INITIAL_HINGE_LIMIT = 45,
    WEAPON_LAUNCHER_HINGE_LIMIT_STEP = 25
};

/** @ghidraAddress USA: 0x800c6978 */
void UpdateRacerWeaponController(WeaponUpdateControllerCandidate *controller,
                                 SceneObject *previous);

#endif
