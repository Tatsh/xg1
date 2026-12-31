#ifndef XG1_N64_WEAPONUPDATE_H
#define XG1_N64_WEAPONUPDATE_H

#include "common/interpolate.h"
#include "common/random.h"
#include "gu.h"
#include "memory.h"
#include "n64/audio/sound.h"
#include "n64/race/racerphysics.h"
#include "n64/weapon/weaponrender_types.h"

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

/** Weapon deploy up offset. */
#define WEAPON_DEPLOY_UP_OFFSET 128.0f
/** Weapon deploy forward offset. */
#define WEAPON_DEPLOY_FORWARD_OFFSET 512.0f
/** Weapon deploy initial up weight. */
#define WEAPON_DEPLOY_INITIAL_UP_WEIGHT 0.01f
/** Launcher initial yaw. */
#define LAUNCHER_INITIAL_YAW 20.0f
/** Launcher initial tip. */
#define LAUNCHER_INITIAL_TIP (-20.0f)
/** Launcher initial height. */
#define LAUNCHER_INITIAL_HEIGHT 40.0f
/** Launcher initial retraction offset. */
#define LAUNCHER_INITIAL_RETRACTION_OFFSET 20.0f
/** Articulated initial yaw. */
#define ARTICULATED_INITIAL_YAW (-62.0f)
/** Articulated initial tip. */
#define ARTICULATED_INITIAL_TIP (-52.0f)
/** Single hinge initial yaw. */
#define SINGLE_HINGE_INITIAL_YAW (-90.0f)
/** Opposing initial yaw. */
#define OPPOSING_INITIAL_YAW (-40.0f)
/** Opposing initial tip. */
#define OPPOSING_INITIAL_TIP 10.0f
/** Fixed hinge initial angle. */
#define FIXED_HINGE_INITIAL_ANGLE (-72.0f)
/** Rising mount initial height. */
#define RISING_MOUNT_INITIAL_HEIGHT 40.0f
/** Rising mount initial tip. */
#define RISING_MOUNT_INITIAL_TIP (-90.0f)
/** Aimed initial tip. */
#define AIMED_INITIAL_TIP (-30.0f)
/** Aimed initial secondary tip. */
#define AIMED_INITIAL_SECONDARY_TIP (-60.0f)
/** Aimed initial height. */
#define AIMED_INITIAL_HEIGHT 16.0f
/** @ghidraAddress USA: 0x8009cf9c */
extern const f32 g_flCoupledHingeInitialTip;
/** Retracting initial yaw. */
#define RETRACTING_INITIAL_YAW 40.0f
/** Retracting initial height. */
#define RETRACTING_INITIAL_HEIGHT (-17.0f)
/** Weapon deploy up weight step. */
#define WEAPON_DEPLOY_UP_WEIGHT_STEP 0.05
/** Weapon deploy up weight maximum test. */
#define WEAPON_DEPLOY_UP_WEIGHT_MAXIMUM_TEST 2.0
/** Weapon deploy up weight maximum. */
#define WEAPON_DEPLOY_UP_WEIGHT_MAXIMUM 2.0f
/** Aimed deploy yaw step. */
#define AIMED_DEPLOY_YAW_STEP 16.0
/** Rotating deploy yaw step. */
#define ROTATING_DEPLOY_YAW_STEP 1.0
/** Rotating deploy tip step. */
#define ROTATING_DEPLOY_TIP_STEP 4.0
/** Rotating deploy secondary step. */
#define ROTATING_DEPLOY_SECONDARY_STEP 2.0
/** Opposing deploy tip step. */
#define OPPOSING_DEPLOY_TIP_STEP 1.0
/** Opposing deploy tip limit. */
#define OPPOSING_DEPLOY_TIP_LIMIT 15.0
/** Retracting deploy secondary step. */
#define RETRACTING_DEPLOY_SECONDARY_STEP 2.0
/** Rising deploy angle start. */
#define RISING_DEPLOY_ANGLE_START (-120.0f)
/** Rising deploy yaw target. */
#define RISING_DEPLOY_YAW_TARGET (-50.0f)
/** Rising deploy tip target. */
#define RISING_DEPLOY_TIP_TARGET (-40.0f)
/** Weapon retract up weight step. */
#define WEAPON_RETRACT_UP_WEIGHT_STEP 0.05
/** Weapon retract up weight minimum test. */
#define WEAPON_RETRACT_UP_WEIGHT_MINIMUM_TEST 1.0
/** Weapon retract up weight minimum. */
#define WEAPON_RETRACT_UP_WEIGHT_MINIMUM 1.0f
/** Serial hinge retraction step. */
#define SERIAL_HINGE_RETRACTION_STEP 6.0
/** Serial hinge retraction limit double. */
#define SERIAL_HINGE_RETRACTION_LIMIT_DOUBLE 30.0
/** Serial tip retraction step. */
#define SERIAL_TIP_RETRACTION_STEP 12.0
/** Serial hinge retraction limit. */
#define SERIAL_HINGE_RETRACTION_LIMIT 30.0f
/** Rising retraction yaw step. */
#define RISING_RETRACTION_YAW_STEP 2.0
/** Rising retraction weight. */
#define RISING_RETRACTION_WEIGHT 256.0f
/** Rising retraction tip target. */
#define RISING_RETRACTION_TIP_TARGET 9.0f
/** Rising retraction height target. */
#define RISING_RETRACTION_HEIGHT_TARGET (-4.0f)
/** Opposing retraction weight. */
#define OPPOSING_RETRACTION_WEIGHT 256.0f
/** Opposing retraction yaw target. */
#define OPPOSING_RETRACTION_YAW_TARGET (-51.0f)
/** Opposing retraction height target. */
#define OPPOSING_RETRACTION_HEIGHT_TARGET (-4.0f)
/** Opposing retraction yaw limit test. */
#define OPPOSING_RETRACTION_YAW_LIMIT_TEST (-45.0)
/** Opposing retraction yaw limit. */
#define OPPOSING_RETRACTION_YAW_LIMIT (-45.0f)
/** Single hinge retraction yaw target. */
#define SINGLE_HINGE_RETRACTION_YAW_TARGET 55.0f
/** Single hinge retraction yaw limit test. */
#define SINGLE_HINGE_RETRACTION_YAW_LIMIT_TEST 50.0
/** Single hinge retraction yaw limit. */
#define SINGLE_HINGE_RETRACTION_YAW_LIMIT 50.0f
/** Single hinge retraction tip step. */
#define SINGLE_HINGE_RETRACTION_TIP_STEP 1.0
/** Single hinge retraction tip reset. */
#define SINGLE_HINGE_RETRACTION_TIP_RESET 15.0
/** Single hinge retraction secondary limit. */
#define SINGLE_HINGE_RETRACTION_SECONDARY_LIMIT 4.0
/** Aimed retraction weight. */
#define AIMED_RETRACTION_WEIGHT 256.0f
/** Aimed retraction tip target. */
#define AIMED_RETRACTION_TIP_TARGET 33.0f
/** Aimed retraction tip limit test. */
#define AIMED_RETRACTION_TIP_LIMIT_TEST 30.0
/** Aimed retraction tip limit. */
#define AIMED_RETRACTION_TIP_LIMIT 30.0f
/** Aimed retraction secondary target. */
#define AIMED_RETRACTION_SECONDARY_TARGET (-132.0f)
/** Aimed retraction secondary limit test. */
#define AIMED_RETRACTION_SECONDARY_LIMIT_TEST (-120.0)
/** Aimed retraction final tip. */
#define AIMED_RETRACTION_FINAL_TIP 30.0f
/** Aimed retraction final secondary. */
#define AIMED_RETRACTION_FINAL_SECONDARY (-120.0f)
/** Spinning mount deploy yaw step. */
#define SPINNING_MOUNT_DEPLOY_YAW_STEP 2.0
/** Spinning mount yaw period. */
#define SPINNING_MOUNT_YAW_PERIOD 360.0f
/** Simple mount yaw step. */
#define SIMPLE_MOUNT_YAW_STEP 2.0
/** Weapon up direction blend. */
#define WEAPON_UP_DIRECTION_BLEND 0.5
/** Weapon up interpolation weight. */
#define WEAPON_UP_INTERPOLATION_WEIGHT 256.0f
/** Weapon offset interpolation weight. */
#define WEAPON_OFFSET_INTERPOLATION_WEIGHT 512.0f
/** Large mount added up. */
#define LARGE_MOUNT_ADDED_UP 40.0f
/** Large mount added forward. */
#define LARGE_MOUNT_ADDED_FORWARD 55.0f
/** Compact mount added up. */
#define COMPACT_MOUNT_ADDED_UP 20.0f
/** Compact mount added forward. */
#define COMPACT_MOUNT_ADDED_FORWARD 60.0f
/** Standard mount added up. */
#define STANDARD_MOUNT_ADDED_UP 40.0f
/** Opposing mount added up. */
#define OPPOSING_MOUNT_ADDED_UP 20.0f
/** Rising mount added up. */
#define RISING_MOUNT_ADDED_UP 10.0
/** Launcher added up. */
#define LAUNCHER_ADDED_UP 10.0
/** Launcher added forward. */
#define LAUNCHER_ADDED_FORWARD 60.0f
/** Animated mount added up. */
#define ANIMATED_MOUNT_ADDED_UP 50.0f
/** Animated mount added forward. */
#define ANIMATED_MOUNT_ADDED_FORWARD 30.0f

/** Opposing deploy secondary step. */
#define OPPOSING_DEPLOY_SECONDARY_STEP 1.0f
/** Opposing deploy secondary limit. */
#define OPPOSING_DEPLOY_SECONDARY_LIMIT 4.0f

/** Weapon ready up weight step. */
#define WEAPON_READY_UP_WEIGHT_STEP 0.05
/** Weapon ready up weight minimum test. */
#define WEAPON_READY_UP_WEIGHT_MINIMUM_TEST 1.0
/** Weapon ready up weight minimum. */
#define WEAPON_READY_UP_WEIGHT_MINIMUM 1.0f
/** Weapon oscillation speed limit. */
#define WEAPON_OSCILLATION_SPEED_LIMIT 50.0f
/** Weapon oscillation speed scale. */
#define WEAPON_OSCILLATION_SPEED_SCALE 0.1
/** Weapon oscillation sine scale. */
#define WEAPON_OSCILLATION_SINE_SCALE 3.0517578125e-05
/** Rising ready height step. */
#define RISING_READY_HEIGHT_STEP 0.1
/** Rising ready height limit test. */
#define RISING_READY_HEIGHT_LIMIT_TEST 6.0
/** Rising ready height reset. */
#define RISING_READY_HEIGHT_RESET 6.0f
/** Rotating ready yaw step. */
#define ROTATING_READY_YAW_STEP 1.0
/** Rotating ready tip step. */
#define ROTATING_READY_TIP_STEP 4.0
/** Rotating ready secondary step. */
#define ROTATING_READY_SECONDARY_STEP 2.0
/** Opposing ready tip step. */
#define OPPOSING_READY_TIP_STEP 1.0
/** Opposing ready tip limit. */
#define OPPOSING_READY_TIP_LIMIT 15.0
/** Retracting ready secondary step. */
#define RETRACTING_READY_SECONDARY_STEP 2.0
/** Opposing active tip step. */
#define OPPOSING_ACTIVE_TIP_STEP 1.0
/** Opposing active tip limit. */
#define OPPOSING_ACTIVE_TIP_LIMIT 5.0
/** Spinning active yaw step. */
#define SPINNING_ACTIVE_YAW_STEP 10.0
/** Cloak fade out tip step. */
#define CLOAK_FADE_OUT_TIP_STEP 0.5
/** Cloak fade out tip reset. */
#define CLOAK_FADE_OUT_TIP_RESET 2.0f
/** Cloak fade in tip step. */
#define CLOAK_FADE_IN_TIP_STEP 0.5
/** Cloak active secondary step. */
#define CLOAK_ACTIVE_SECONDARY_STEP 3.0
/** Speed siphon direction interpolation weight. */
#define SPEED_SIPHON_DIRECTION_INTERPOLATION_WEIGHT 256.0f

/** Large mount release yaw step. */
#define LARGE_MOUNT_RELEASE_YAW_STEP 2.0
/** Large mount release tip limit. */
#define LARGE_MOUNT_RELEASE_TIP_LIMIT 90.0
/** Large mount release tip step. */
#define LARGE_MOUNT_RELEASE_TIP_STEP 5.0
/** Large mount release height limit. */
#define LARGE_MOUNT_RELEASE_HEIGHT_LIMIT (-20.0)
/** Large mount release final tip. */
#define LARGE_MOUNT_RELEASE_FINAL_TIP 90.0f
/** Large mount release height step. */
#define LARGE_MOUNT_RELEASE_HEIGHT_STEP 1.0
/** Large mount release final height. */
#define LARGE_MOUNT_RELEASE_FINAL_HEIGHT (-20.0f)
/** Fixed mount release angle limit. */
#define FIXED_MOUNT_RELEASE_ANGLE_LIMIT (-72.0)
/** Fixed mount release angle step. */
#define FIXED_MOUNT_RELEASE_ANGLE_STEP 6.0
/** Fixed mount release final angle. */
#define FIXED_MOUNT_RELEASE_FINAL_ANGLE (-72.0f)
/** Rising mount release yaw step. */
#define RISING_MOUNT_RELEASE_YAW_STEP 2.0
/** Rising mount release weight. */
#define RISING_MOUNT_RELEASE_WEIGHT 256.0f
/** Rising mount release tip target. */
#define RISING_MOUNT_RELEASE_TIP_TARGET (-99.0f)
/** Rising mount release height target. */
#define RISING_MOUNT_RELEASE_HEIGHT_TARGET 44.0f
/** Rising mount release tip limit test. */
#define RISING_MOUNT_RELEASE_TIP_LIMIT_TEST (-90.0)
/** Rising mount release final tip. */
#define RISING_MOUNT_RELEASE_FINAL_TIP (-90.0f)
/** Rising mount release final height. */
#define RISING_MOUNT_RELEASE_FINAL_HEIGHT 40.0f
/** Launcher release weight. */
#define LAUNCHER_RELEASE_WEIGHT 256.0f
/** Launcher release yaw target. */
#define LAUNCHER_RELEASE_YAW_TARGET 25.0f
/** Launcher release height target. */
#define LAUNCHER_RELEASE_HEIGHT_TARGET 44.0f
/** Launcher release yaw limit test. */
#define LAUNCHER_RELEASE_YAW_LIMIT_TEST 20.0
/** Launcher release final yaw. */
#define LAUNCHER_RELEASE_FINAL_YAW 20.0f
/** Launcher release final height. */
#define LAUNCHER_RELEASE_FINAL_HEIGHT 40.0f
/** Rising ready release tip target. */
#define RISING_READY_RELEASE_TIP_TARGET 10.0f
/** Rising ready release height start. */
#define RISING_READY_RELEASE_HEIGHT_START 6.0f
/** Rising ready release height end. */
#define RISING_READY_RELEASE_HEIGHT_END 16.0f
/** Rotating release yaw step. */
#define ROTATING_RELEASE_YAW_STEP 1.0
/** Rotating release tip step. */
#define ROTATING_RELEASE_TIP_STEP 4.0
/** Rotating release secondary step. */
#define ROTATING_RELEASE_SECONDARY_STEP 2.0
/** Opposing release tip step. */
#define OPPOSING_RELEASE_TIP_STEP 1.0
/** Opposing release tip limit. */
#define OPPOSING_RELEASE_TIP_LIMIT 15.0
/** Opposing release secondary step. */
#define OPPOSING_RELEASE_SECONDARY_STEP 1.0f
/** Opposing release secondary limit. */
#define OPPOSING_RELEASE_SECONDARY_LIMIT 4.0f
/** Rotating beam release yaw end. */
#define ROTATING_BEAM_RELEASE_YAW_END 30.0f
/** Rotating beam release yaw start. */
#define ROTATING_BEAM_RELEASE_YAW_START 40.0f
/** Rotating beam release secondary step. */
#define ROTATING_BEAM_RELEASE_SECONDARY_STEP 2.0
/** Rotating beam release tip end. */
#define ROTATING_BEAM_RELEASE_TIP_END 70.0f
/** Rotating beam release height start. */
#define ROTATING_BEAM_RELEASE_HEIGHT_START (-17.0f)
/** Rotating beam release height end. */
#define ROTATING_BEAM_RELEASE_HEIGHT_END (-34.0f)
/** Rotating beam elapsed step. */
#define ROTATING_BEAM_ELAPSED_STEP 1.0
/** Aimed release tip limit test. */
#define AIMED_RELEASE_TIP_LIMIT_TEST 60.0
/** Aimed release final tip. */
#define AIMED_RELEASE_FINAL_TIP 60.0f
/** Aimed release secondary limit test. */
#define AIMED_RELEASE_SECONDARY_LIMIT_TEST 120.0
/** Aimed release final secondary. */
#define AIMED_RELEASE_FINAL_SECONDARY 120.0f
/** Aimed release direction weight. */
#define AIMED_RELEASE_DIRECTION_WEIGHT 256.0f
/** Weapon detachment initial speed. */
#define WEAPON_DETACHMENT_INITIAL_SPEED 20.0f
/** Rotating detached yaw step. */
#define ROTATING_DETACHED_YAW_STEP 1.0
/** Rotating detached tip step. */
#define ROTATING_DETACHED_TIP_STEP 4.0
/** Rotating detached secondary step. */
#define ROTATING_DETACHED_SECONDARY_STEP 2.0
/** Opposing detached tip step. */
#define OPPOSING_DETACHED_TIP_STEP 1.0
/** Opposing detached tip limit. */
#define OPPOSING_DETACHED_TIP_LIMIT 15.0
/** Opposing detached secondary step. */
#define OPPOSING_DETACHED_SECONDARY_STEP 1.0f
/** Opposing detached secondary limit. */
#define OPPOSING_DETACHED_SECONDARY_LIMIT 4.0f
/** Spinning detached yaw step. */
#define SPINNING_DETACHED_YAW_STEP 2.0
/** Rotating beam detached secondary step. */
#define ROTATING_BEAM_DETACHED_SECONDARY_STEP 2.0
/** Animated detached angle start. */
#define ANIMATED_DETACHED_ANGLE_START (-120.0f)
/** Animated detached yaw end. */
#define ANIMATED_DETACHED_YAW_END (-50.0f)
/** Animated detached tip end. */
#define ANIMATED_DETACHED_TIP_END (-40.0f)
/** Aimed detached direction weight. */
#define AIMED_DETACHED_DIRECTION_WEIGHT 256.0f
/** Weapon detached up weight step. */
#define WEAPON_DETACHED_UP_WEIGHT_STEP 0.01
/** Weapon detached gravity scale. */
#define WEAPON_DETACHED_GRAVITY_SCALE 0.5f

/** First sweep impact damage. */
#define FIRST_SWEEP_IMPACT_DAMAGE 1.0f
/** First sweep energy velocity scale. */
#define FIRST_SWEEP_ENERGY_VELOCITY_SCALE 0.0099
/** First sweep impact length inset. */
#define FIRST_SWEEP_IMPACT_LENGTH_INSET 50.0
/** First sweep impact length scale. */
#define FIRST_SWEEP_IMPACT_LENGTH_SCALE 0.005
/** First sweep impact world scale. */
#define FIRST_SWEEP_IMPACT_WORLD_SCALE 200.0
/** Second sweep impact damage. */
#define SECOND_SWEEP_IMPACT_DAMAGE 1.0f
/** Second sweep energy velocity scale. */
#define SECOND_SWEEP_ENERGY_VELOCITY_SCALE 0.0099
/** Second sweep impact length inset. */
#define SECOND_SWEEP_IMPACT_LENGTH_INSET 50.0
/** Second sweep impact length scale. */
#define SECOND_SWEEP_IMPACT_LENGTH_SCALE 0.005
/** Second sweep impact world scale. */
#define SECOND_SWEEP_IMPACT_WORLD_SCALE 200.0
/** Sweep length growth limit. */
#define SWEEP_LENGTH_GROWTH_LIMIT 1.0f
/** First sweep length step. */
#define FIRST_SWEEP_LENGTH_STEP 0.05
/** Second sweep length step. */
#define SECOND_SWEEP_LENGTH_STEP 0.05
/** First sweep origin offset. */
#define FIRST_SWEEP_ORIGIN_OFFSET 30.0
/** First sweep world length scale. */
#define FIRST_SWEEP_WORLD_LENGTH_SCALE 200.0
/** First sweep racer hit range scale. */
#define FIRST_SWEEP_RACER_HIT_RANGE_SCALE 250.0
/** First sweep racer hit radius. */
#define FIRST_SWEEP_RACER_HIT_RADIUS 100.0
/** First sweep track impact flash. */
#define FIRST_SWEEP_TRACK_IMPACT_FLASH 1.0f
/** First sweep track length scale. */
#define FIRST_SWEEP_TRACK_LENGTH_SCALE 0.005
/** Second sweep origin offset. */
#define SECOND_SWEEP_ORIGIN_OFFSET 60.0
/** Second sweep world length scale. */
#define SECOND_SWEEP_WORLD_LENGTH_SCALE 200.0
/** Second sweep racer hit range scale. */
#define SECOND_SWEEP_RACER_HIT_RANGE_SCALE 250.0
/** Second sweep racer hit radius. */
#define SECOND_SWEEP_RACER_HIT_RADIUS 100.0
/** Second sweep track impact flash. */
#define SECOND_SWEEP_TRACK_IMPACT_FLASH 1.0f
/** Second sweep track length scale. */
#define SECOND_SWEEP_TRACK_LENGTH_SCALE 0.005
/** Sweeping beam yaw step. */
#define SWEEPING_BEAM_YAW_STEP 10.0
/** Sweeping beam yaw period. */
#define SWEEPING_BEAM_YAW_PERIOD 360.0f
/** Launcher retraction step. */
#define LAUNCHER_RETRACTION_STEP 1.5
/** Launcher hinge and cover step. */
#define LAUNCHER_HINGE_AND_COVER_STEP 2.0
/** Odd launcher emission frames. */
#define ODD_LAUNCHER_EMISSION_FRAMES 10.0f
/** Odd launcher projectile offset x. */
#define ODD_LAUNCHER_PROJECTILE_OFFSET_X 29.521347f
/** Odd launcher projectile offset y. */
#define ODD_LAUNCHER_PROJECTILE_OFFSET_Y (-2.498344f)
/** Odd launcher projectile offset z. */
#define ODD_LAUNCHER_PROJECTILE_OFFSET_Z (-0.247881f)
/** Even launcher emission frames. */
#define EVEN_LAUNCHER_EMISSION_FRAMES 10.0f
/** Even launcher projectile offset x. */
#define EVEN_LAUNCHER_PROJECTILE_OFFSET_X (-29.906414f)
/** Even launcher projectile offset y. */
#define EVEN_LAUNCHER_PROJECTILE_OFFSET_Y (-2.423225f)
/** Even launcher projectile offset z. */
#define EVEN_LAUNCHER_PROJECTILE_OFFSET_Z (-0.251734f)
/** Odd launcher cover open step. */
#define ODD_LAUNCHER_COVER_OPEN_STEP 10.0
/** Odd launcher cover open limit test. */
#define ODD_LAUNCHER_COVER_OPEN_LIMIT_TEST (-20.0)
/** Odd launcher cover open limit. */
#define ODD_LAUNCHER_COVER_OPEN_LIMIT (-20.0f)
/** Even launcher cover open step. */
#define EVEN_LAUNCHER_COVER_OPEN_STEP 10.0
/** Even launcher cover open limit test. */
#define EVEN_LAUNCHER_COVER_OPEN_LIMIT_TEST (-20.0)
/** Even launcher cover open limit. */
#define EVEN_LAUNCHER_COVER_OPEN_LIMIT (-20.0f)
/** Odd launcher retraction reset. */
#define ODD_LAUNCHER_RETRACTION_RESET 20.0f
/** Even launcher retraction reset. */
#define EVEN_LAUNCHER_RETRACTION_RESET 20.0f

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
