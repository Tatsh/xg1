#ifndef XG1_RACERPHYSICS_DRAFT_H
#define XG1_RACERPHYSICS_DRAFT_H

#include "math.h"
#include "matrix.h"
#include "n64/drafts/pathresolve.h"
#include "n64/finishranking.h"
#include "n64/racerrankings.h"
#include "n64/spatialsound.h"
#include "racer.h"
#include "random.h"
#include "recoveryportal.h"
#include "scene.h"
#include "trackpath.h"
#include "trackrecords.h"
#include "vector.h"

typedef struct RacerTriangleParticleEmitter RacerTriangleParticleEmitter;

typedef struct {
    u16 buttons;
    s8 stickX;
    s8 stickY;
} RacerPhysicsInput;

typedef struct {
    u32 speedControlMask;
    u32 secondaryActionMask;
    u32 cameraCycleMask;
    u32 forcedMovementButtonMask;
    u32 boostButtonMask;
    u32 primaryFireMask;
    u32 weaponFireMask;
    u32 racerLabelDisplayMask;        /* +0x1c */
    u32 unrecoveredActionBindings[1]; /* +0x20 */
} RacerPhysicsInputMapping;

/** @ghidraAddress USA: 0x800956d8 */
extern RacerPhysicsInputMapping g_adRacerInputMappings[4];

typedef struct {
    TrackPathProbeCandidate path;
    s32 unrecoveredTrackState[2]; /*!< Reset-only words at 0xa4; semantic recovery is unfinished. */
    s32 racePosition;
    s32 lapProgressOrderIndex;
    s32 aiPassSide;             /* +0xb4 */
    u8 unrecoveredProbeTail[4]; /* +0xb8 */
} RacerTrackProbeCandidate;

struct RacerPhysicsVehicleParametersCandidate {
    f32 acceleration;
    f32 longitudinalDrag;
    f32 directionResponseSpeedOffset;
    f32 directionResponseSpeedDivisor;
    u8 unrecoveredHandlingParameters[4]; /* +0x10 */
    f32 lateralFriction;                 /* +0x14 */
    s32 primaryWeaponType; /*!< Initial primary weapon code copied to the racer, at 0x18. */
    s32 unrecoveredGripParameters[1]; /*!< Copied to track reset storage; meaning unfinished. */
    s32 vehicleIndex;                 /* +0x20 */
    f32 collisionWeight;
};

/* Incomplete model prefix; allocation and array strides require the full asset record. */
typedef struct {
    Gfx *secondaryChassisDisplayList;
    Gfx *frontChassisDisplayList;
    Gfx *rearHighDetailDisplayList;
    Gfx *rearLowDetailDisplayList;
    u16 *palette;
    u8 *animatedTexture;
    f32 chassisOrigins[2][3]; /* +0x18 */
    f32 movementProbeRadius;
    f32 rearRenderHeight;
} RacerPhysicsModelCandidate;

typedef struct RacerPhysicsStateCandidate {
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
    s32 score;             /*!< Current racer score at offset 0x484. */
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
    s32 remainingWeaponShots; /* +0x4dc */
    u8 unknownWeaponState[4]; /* +0x4e0 */
    f32 weaponAimDirection[3];
    s32 nPendingWeapon;
    s32 weaponFireEvent;
    f32 weaponMountPositions[RACER_WEAPON_MOUNT_COUNT][3];
    struct RacerWeaponControllerCandidate *weaponController; /* +0x534 */
    RacerTriangleParticleEmitter *particleEmitter;           /* +0x538 */
    f32 frameDisplacement[3];                                /* +0x53c */
    RacerTrackProbeCandidate trackProbe;                     /* +0x548 */
    s32 finishState;                                         /* +0x604 */
    s32 finishPosition;                                      /* +0x608 */
    s32 finishLapTicks;                                      /* +0x60c */
    s32 cachedHudSpeed;                                      /* +0x610 */
    s32 cachedHudHealth;                                     /* +0x614 */
    RacerMovementContactCandidate cachedFrontTrackContact;   /* +0x618 */
    RacerMovementContactCandidate cachedRearTrackContact;    /* +0x638 */
    s32 frontContactFrames;                                  /* +0x658 */
    s32 rearContactFrames;                                   /* +0x65c */
    s32 storedPortalProgress;                                /* +0x660 */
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
    f32 chaseLongitudinalCorrection;                    /* +0x70c, chase control mode */
    f32 chaseLateralCorrection;                         /* +0x710, chase control mode */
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
} RacerPhysicsStateCandidate;

/** @ghidraAddress USA: 0x80163130 */
extern RacerPhysicsStateCandidate g_adRacerPhysicsStates[];
/** @ghidraAddress USA: 0x80167668 */
extern s32 g_nRacerMovementMode;
/** @ghidraAddress USA: 0x80095f68 */
extern u32 g_dwRacerInputOptions;
/** @ghidraAddress USA: 0x8009bb9c */
extern const f32 g_flInputSpeedTarget;
/** @ghidraAddress USA: 0x8009bba0 */
extern const f32 g_flInputSpeedRiseLimit;
/** @ghidraAddress USA: 0x8009bba8 */
extern const f64 g_dInputSpeedRiseFactor;
/** @ghidraAddress USA: 0x8009bbb0 */
extern const f32 g_flInputSpeedFallLimit;
/** @ghidraAddress USA: 0x8009bbb8 */
extern const f64 g_dInputSpeedFallFactor;
/** @ghidraAddress USA: 0x8009bbc0 */
extern const f32 g_flInitialVelocitySpeedLimit;
/** @ghidraAddress USA: 0x8009bbc4 */
extern const f32 g_flInitialVelocityScale;
/** @ghidraAddress USA: 0x8009bbc8 */
extern const f64 g_dFinishDirectionTurnFactor;
/** @ghidraAddress USA: 0x8009bbd0 */
extern const f32 g_flFinishDriftTarget;
/** @ghidraAddress USA: 0x8009bbd8 */
extern const f64 g_dFinishDriftResponse;

typedef struct {
    s32 mode;
    s32 recordTrackIndex;
} RacerRaceConfigurationCandidate;

/** @ghidraAddress USA: 0x801771b8 */
extern s32 g_nFinishDetectionDisabled;
/**
 * Saved local-player count used for human-racer selection and projectile tracking sound.
 * Zero selects demo viewport handling during race initialisation.
 * @ghidraAddress USA: 0x80168814
 */
extern s32 g_nRaceLocalPlayerCount;
/** @ghidraAddress USA: 0x801687a4 */
extern RacerRaceConfigurationCandidate g_sPhysicsRaceConfiguration;
/** @ghidraAddress USA: 0x801676e0 */
extern RacerTrackRecordCandidate g_adPhysicsTrackRecords[];
/** @ghidraAddress USA: 0x8009bbe0 */
extern const f32 g_flLapWeaponEnergyReset;
/** @ghidraAddress USA: 0x80106eb8 */
extern u32 g_dwLastRacerInputButtons;
/** @ghidraAddress USA: 0x8009bbe4 */
extern const f32 g_flSteeringDisruptionScale;
/** @ghidraAddress USA: 0x8009bbe8 */
extern const f32 g_flSteeringDisruptionBase;
/** @ghidraAddress USA: 0x8009bbec */
extern const f32 g_flSteeringMinimum;
/** @ghidraAddress USA: 0x8009bbf0 */
extern const f32 g_flSteeringMaximum;
/** @ghidraAddress USA: 0x8009bbf4 */
extern const f32 g_flSteeringNormalizationScale;
/** @ghidraAddress USA: 0x8009bbf8 */
extern const f64 g_dSteeringCurveWeight;
/** @ghidraAddress USA: 0x8009bc00 */
extern const f32 g_flRacerProximityBase;
/** @ghidraAddress USA: 0x8009bc08 */
extern const f64 g_dRacerCollisionExtentScale;
/** @ghidraAddress USA: 0x8009bc10 */
extern const f64 g_dCollisionWeightComplement;
/** @ghidraAddress USA: 0x8009bc18 */
extern const f32 g_flCollisionWeightComplement;
/** @ghidraAddress USA: 0x8009bc1c */
extern const f32 g_flCollisionSoundLimitTest;
/** @ghidraAddress USA: 0x8009bc20 */
extern const f32 g_flCollisionSoundLimitValue;
/** @ghidraAddress USA: 0x8009bc24 */
extern const f32 g_flCollisionSoundClampTest;
/** @ghidraAddress USA: 0x8009bc28 */
extern const f32 g_flCollisionSoundClampValue;
/** @ghidraAddress USA: 0x8009bc2c */
extern const f32 g_flRacerProximityScale;

/* Incomplete race setup prefix; extend before allocating or traversing setup records. */
typedef struct {
    f32 distanceResponse;
    s32 aiFireSuppressionChance;
    s32 aiFireDelayFrames;
    f32 fasterNeighborResponse;
    f32 slowerNeighborResponse;
} RacerNeighborResponseCandidate;

/** @ghidraAddress USA: 0x80169ad8 */
extern RacerNeighborResponseCandidate *g_pRacerNeighborResponse;
/** @ghidraAddress USA: 0x8009bc30 */
extern const f64 g_dRacerGapResponseScale;
/** @ghidraAddress USA: 0x8009bc38 */
extern const f32 g_flFasterNeighborSpeedMargin;
/** @ghidraAddress USA: 0x8009bc3c */
extern const f32 g_flSlowerNeighborSpeedMargin;
/** @ghidraAddress USA: 0x8009bc40 */
extern const f64 g_dChassisAlignmentMinimum;
/** @ghidraAddress USA: 0x8009bc48 */
extern const f64 g_dChassisAlignmentLowerCorrection;
/** @ghidraAddress USA: 0x8009bc50 */
extern const f64 g_dChassisAlignmentMaximum;
/** @ghidraAddress USA: 0x80095688 */
extern s32 g_nLoadedRaceTrackIndex;
/** @ghidraAddress USA: 0x8009bc58 */
extern const f64 g_dRearMovementHeldResponse;
/** @ghidraAddress USA: 0x8009bc60 */
extern const f64 g_dRearMovementAlternateResponse;
/** @ghidraAddress USA: 0x8009bc68 */
extern const f64 g_dRearMovementDefaultResponse;
/** @ghidraAddress USA: 0x8009bc70 */
extern const f32 g_flRearProbeCorrectionLimitScale;
/** @ghidraAddress USA: 0x8009bc74 */
extern const f32 g_flTrackCrossingVelocityScale;
/** @ghidraAddress USA: 0x8009bc78 */
extern const f64 g_dDirectionResponseMaximumTest;
/** @ghidraAddress USA: 0x8009bc80 */
extern const f32 g_flDirectionResponseMaximum;
/** @ghidraAddress USA: 0x8009bc88 */
extern const f64 g_dDirectionResponseMinimumTest;
/** @ghidraAddress USA: 0x8009bc90 */
extern const f32 g_flDirectionResponseMinimum;
/** @ghidraAddress USA: 0x8009bc98 */
extern const f64 g_dBoostActivationStrengthLimit;
/** @ghidraAddress USA: 0x8009bca0 */
extern const f64 g_dBoostActivationStrengthIncrease;
/** @ghidraAddress USA: 0x8009bca8 */
extern const f64 g_dBoostDecayPerFrame;
/** @ghidraAddress USA: 0x8009bcb0 */
extern const f32 g_flContactRumbleThreshold;
/** @ghidraAddress USA: 0x8009bcb4 */
extern const f32 g_flDefaultContactRumbleThreshold;
/** @ghidraAddress USA: 0x8009bcb8 */
extern const f32 g_flContactRumbleScale;
/** @ghidraAddress USA: 0x8009bcbc */
extern const f32 g_flContactRumbleMaximum;
/** @ghidraAddress USA: 0x8009bcc0 */
extern const f32 g_flContactRumbleMinimum;
/** @ghidraAddress USA: 0x8009bcc4 */
extern const f32 g_flContactSoundImpactMaximum;
/** @ghidraAddress USA: 0x8009bcc8 */
extern const f32 g_flAlternateContactSoundThreshold;
/** @ghidraAddress USA: 0x8009bcd0 */
extern const f64 g_dAlternateContactSoundScale;
/** @ghidraAddress USA: 0x8009bcd8 */
extern const f64 g_dAlternateContactSoundMaximum;
/** @ghidraAddress USA: 0x8009bce0 */
extern const f32 g_flDefaultContactSoundThreshold;
/** @ghidraAddress USA: 0x8009bce8 */
extern const f64 g_dDefaultContactSoundScale;
/** @ghidraAddress USA: 0x8009bcf0 */
extern const f64 g_dDefaultContactSoundMaximum;
/** @ghidraAddress USA: 0x8009bcf8 */
extern const f32 g_flSteeringSpeedReference;
/** @ghidraAddress USA: 0x8009bcfc */
extern const f32 g_flSteeringLowSpeedScale;
/** @ghidraAddress USA: 0x8009bd00 */
extern const f32 g_flSteeringBaseScale;
/** @ghidraAddress USA: 0x8009bd08 */
extern const f64 g_dSteeringAngleScale;
/** @ghidraAddress USA: 0x8009bd10 */
extern const f64 g_dTrackDirectionProjectionMinimum;
/** @ghidraAddress USA: 0x8009bd18 */
extern const f32 g_flTrackDirectionNudge;
/** @ghidraAddress USA: 0x8009bd1c */
extern const f32 g_flNegativeTrackSideNudge;
/** @ghidraAddress USA: 0x8009bd20 */
extern const f32 g_flPositiveTrackSideNudge;
/** @ghidraAddress USA: 0x80106e38 */
extern const f32 g_afContactLongitudinalDrag[];
/** @ghidraAddress USA: 0x80106df8 */
extern const f32 g_afContactTraction[];
/** @ghidraAddress USA: 0x8009bd24 */
extern const f32 g_flLowSpeedBrakeThreshold;
/** @ghidraAddress USA: 0x8009bd28 */
extern const f64 g_dLowSpeedBrakeImpulse;
/** @ghidraAddress USA: 0x8009bd30 */
extern const f32 g_flBrakeSpeedReference;
/** @ghidraAddress USA: 0x8009bd34 */
extern const f32 g_flHighSpeedBrakeDragScale;
/** @ghidraAddress USA: 0x8009bd38 */
extern const f32 g_flLowSpeedBrakeDragBase;
/** @ghidraAddress USA: 0x8009bd3c */
extern const f32 g_flHeldSlidePositiveThreshold;
/** @ghidraAddress USA: 0x8009bd40 */
extern const f32 g_flHeldSlideNegativeThreshold;
/** @ghidraAddress USA: 0x8009bd48 */
extern const f64 g_dSlidePositiveThreshold;
/** @ghidraAddress USA: 0x8009bd50 */
extern const f64 g_dSlideNegativeThreshold;
/** @ghidraAddress USA: 0x8009bd58 */
extern const f64 g_dHeldLateralFrictionScale;
/** @ghidraAddress USA: 0x80167c20 */
extern f32 g_flAccelerationRaceScale;
/** @ghidraAddress USA: 0x8009bd60 */
extern const f64 g_dAccelerationOptionScale;
/** @ghidraAddress USA: 0x8009bd68 */
extern const f32 g_flAccelerationSpeedGapThreshold;
/** @ghidraAddress USA: 0x8009bd6c */
extern const f32 g_flNearTargetBoostUnit;
/** @ghidraAddress USA: 0x8009bd70 */
extern const f64 g_dNearTargetAccelerationScale;
/** @ghidraAddress USA: 0x8009bd78 */
extern const f32 g_flFarTargetBoostUnit;
/** @ghidraAddress USA: 0x8009bd80 */
extern const f64 g_dFarTargetAccelerationScale;
/** @ghidraAddress USA: 0x8009bd88 */
extern const f64 g_dFarTargetAccelerationReduction;
/** @ghidraAddress USA: 0x8009bd90 */
extern const f64 g_dBankResponse;
/** @ghidraAddress USA: 0x8009bd98 */
extern const f64 g_dRearContactParallelPerturbation;
/** @ghidraAddress USA: 0x8009bda0 */
extern const f32 g_flAirborneSpeedTarget;
/** @ghidraAddress USA: 0x8009bda8 */
extern const f64 g_dAirborneSpeedRiseFactor;
/** @ghidraAddress USA: 0x8009bdb0 */
extern const f64 g_dAirborneSpeedDecay;
/** @ghidraAddress USA: 0x8009bdb8 */
extern const f32 g_flGroundSpeedSnapPositive;
/** @ghidraAddress USA: 0x8009bdbc */
extern const f32 g_flGroundSpeedSnapNegative;
/** @ghidraAddress USA: 0x8009bdc0 */
extern const f32 g_flGroundSpeedSlowResponseThreshold;
/** @ghidraAddress USA: 0x8009bdc8 */
extern const f64 g_dGroundSpeedSlowResponse;
/** @ghidraAddress USA: 0x8009bdd0 */
extern const f64 g_dGroundSpeedFastResponse;
/** @ghidraAddress USA: 0x8009bdd8 */
extern const f32 g_flTravelPhasePeriod;
/** @ghidraAddress USA: 0x8009bddc */
extern const f32 g_flPitchInputMinimum;
/** @ghidraAddress USA: 0x8009bde0 */
extern const f32 g_flPitchInputMaximum;
/** @ghidraAddress USA: 0x8009bde4 */
extern const f32 g_flPitchInputScale;
/** @ghidraAddress USA: 0x8009bde8 */
extern const f32 g_flChassisPositionInterpolation;
/** @ghidraAddress USA: 0x8009bdf0 */
extern const f64 g_dFrontPitchGravityScale;
/** @ghidraAddress USA: 0x8009bdf8 */
extern const f64 g_dRearPitchGravityScale;
/** @ghidraAddress USA: 0x8009be00 */
extern const f64 g_dGravityUnit;
/** @ghidraAddress USA: 0x8009be08 */
extern const f32 g_flSteeringDisruptionDecay;
/** @ghidraAddress USA: 0x8009be10 */
extern const f64 g_dSecondaryPointMinimumTest;
/** @ghidraAddress USA: 0x8009be18 */
extern const f32 g_flRearSecondaryPointMinimum;
/** @ghidraAddress USA: 0x8009be1c */
extern const f32 g_flSecondaryPointMaximum;
/** @ghidraAddress USA: 0x8009be20 */
extern const f32 g_flFrontSecondaryPointMinimum;
/** @ghidraAddress USA: 0x8009be24 */
extern const f32 g_flRecoveryTrackDistance;
/** @ghidraAddress USA: 0x8009be28 */
extern const f64 g_dParticleDirectionPerturbation;
/** @ghidraAddress USA: 0x8009be30 */
extern const f64 g_dParticleRearOffset;
/** @ghidraAddress USA: 0x8009be38 */
extern const f64 g_dParticleUpVelocity;
/** @ghidraAddress USA: 0x8009be40 */
extern const f32 g_flParticleGravityScale;

enum {
    RACER_COLLISION_INPUT_EFFECT_FRAMES = 20,
    RACER_COLLISION_SOUND_INTERVAL = 15,
    RACER_COLLISION_SOUND = 7,
    RACER_COLLISION_SOUND_SCALE = 4096,
    RACER_LAP_PROGRESS_PERIOD = 65536,
    RACER_GAP_RESPONSE_START = 600,
    RACER_NEIGHBOR_RESPONSE_RANGE = 1000,
    RACER_ALTERNATE_MOVEMENT_SCENE = 17,
    RACER_BOOST_CHARGE_TIMER = 360,
    RACER_CONTACT_PERSISTENCE_FRAMES = 10,
    RACER_EVENT_BOOST_ACTIVATED = 1,
    RACER_OPTION_UNLIMITED_BOOST = 0x800,
    RACER_OPTION_INCREASED_ACCELERATION = 0x200,
    RACER_MOVEMENT_EFFECT_NONE = 0,
    RACER_MOVEMENT_EFFECT_HELD_SLIDE = 1,
    RACER_MOVEMENT_EFFECT_SLIDE,
    RACER_MOVEMENT_EFFECT_BOOST
};

enum {
    RACER_RECOVERY_IDLE,
    RACER_RECOVERY_ACTIVE,
    RACER_RECOVERY_COMPLETE,
    RACER_RECOVERY_REQUESTED,
    RACER_CONTACT_MASK_RECOVERY_PORTAL = 0x10,
    RACER_PARTICLE_RANDOM_RANGE = 10,
    RACER_PARTICLE_RANDOM_CENTER = 5
};

/**
 * Play a racer's spatial sound at full initial volume.
 * Finished racers use the nearest listener; other racers use their assigned listener.
 * @param racer Racer supplying position, frame displacement, and listener state.
 * @param sample Sound sample index.
 * @pre The racer and sound system are initialised.
 * @ghidraAddress USA: 0x8005a63c
 */
void PlayRacerSpatialSound(RacerPhysicsStateCandidate *racer, s32 sample);
/** @ghidraAddress USA: 0x800a2e38 */
void UpdateRacerFollowCamera(RacerCameraState *camera, s32 reset);
/**
 * Apply a directional hit to a racer unless a protective or area field is active.
 * Replace an all-zero direction with a small positive vector, then store the direction.
 * Positive damage requests rumble, records the hit tick, and can drop a score item in
 * score mode. Negative damage is treated as unsigned magnitude without those effects.
 * Scale damage by the racer's multiplier, halve it while finish detection is disabled,
 * set impactPending, and clamp resulting health to zero.
 * @param racer Writable racer whose direction, event state, and health are updated.
 * @param direction Writable three-component direction; all-zero vectors receive a bias.
 * @param damage Signed damage magnitude; only positive values cause rumble and score drop.
 * @ghidraAddress USA: 0x800b3868
 */
void ApplyRacerImpactDamage(RacerPhysicsStateCandidate *racer, f32 *direction, f32 damage);
/**
 * Drop one score pickup when a qualifying racer takes damage.
 * @param racer Writable racer with score and drop-timing state.
 * @ghidraAddress USA: 0x80104974
 */
void DropRacerScoreItemOnDamage(RacerPhysicsStateCandidate *racer);
/** Spatialise and queue a racer sound using its position and frame displacement.
 * A racer outside the finish state uses its assigned listener; a finished racer searches
 * all listeners. A sound outside audible range is not queued.
 * @param racer Readable complete racer state with position, displacement, and listener index.
 * @param sample Sound-effect sample identifier forwarded to the queue.
 * @param value Initial sound volume in signed 16.16 units.
 * @pre Audio listener snapshots and the sound-effect queue are initialised.
 * @ghidraAddress USA: 0x8005a6a0
 */
void PlayRacerSpatialSoundWithParameters(RacerPhysicsStateCandidate *racer, s32 sample, s32 value);
/** Query movement collision against the active level's relocated data root.
 * @param previous Readable previous world position, three floats.
 * @param position Writable current world position, three floats.
 * @param radius Nonnegative sweep padding in world units.
 * @param contact Writable collision contact and correction result.
 * @pre The active level runtime and its data root are initialized; query inputs satisfy
 * QuerySweptTrackCollision's geometry and aliasing requirements.
 * @ghidraAddress USA: 0x800b16ac
 */
void RunActiveTrackMovementProbe(f32 *previous,
                                 f32 *position,
                                 s32 radius,
                                 RacerMovementContactCandidate *contact);
/** Query two-sided track crossings against the active level's grid.
 * @param front Readable first three-component world position.
 * @param rear Writable second three-component world position.
 * @param correction Writable three-component crossing correction.
 * @pre The active level and its relocated data root are initialized; inputs satisfy
 * QueryTwoSidedCrossingsInTrackGrid's storage and geometry requirements.
 * @ghidraAddress USA: 0x800b172c
 */
void QueryCurrentTrackTwoSidedCrossings(f32 *front, f32 *rear, f32 *correction);
/** Extend the racer's controller rumble when the requested duration exceeds the current value.
 * Reject a negative or nonlocal racer index, a finished racer, or a controller port outside
 * zero through three. An eligible longer request replaces duration and activation period,
 * and sets its decay threshold from the three-times-duration product wrapped to 32 bits,
 * interpreted as signed, and divided by four with truncation towards zero.
 * @param racer Readable racer with a valid associated active profile when its index is local.
 * @param frames Remaining eligible effect updates requested, rather than motor intensity.
 * @param randomActivationPeriod Positive one-in-N motor activation period; nonpositive values
 * use the remaining-duration decay schedule.
 * @pre Racer, profile table, and shared rumble arrays remain valid and are accessed serially.
 * @ghidraAddress USA: 0x8007500c
 */
void RequestRacerControllerRumble(RacerPhysicsStateCandidate *racer,
                                  s32 frames,
                                  s32 randomActivationPeriod);
/** Emit one racer triangle particle into the first inactive slot when the emitter is ready.
 * The position, velocity, and acceleration triples are copied into the slot. Modes one and two
 * choose one of five palette colours; modes three and four choose one of four larger-scale colours.
 * Other nonzero modes use the first colour and the default scale. A successful emission starts a
 * two-tick cooldown and increments the active count.
 * @param emitter Writable emitter with fifteen particle slots.
 * @param position Readable three-component initial position.
 * @param velocity Readable three-component initial velocity.
 * @param acceleration Readable three-component velocity increment.
 * @param mode Particle palette and scale selection; zero disables emission.
 * @ghidraAddress USA: 0x80101704
 */
void EmitRacerTriangleParticle(RacerTriangleParticleEmitter *emitter,
                               f32 *position,
                               f32 *velocity,
                               f32 *acceleration,
                               s32 mode);
/** Insert a ready boost charge at the front of a racer's six-slot timer queue.
 * Existing timers shift toward the tail. A full queue is left unchanged.
 * @param racer Writable racer with a valid boost-timer count from zero through six.
 * @return One when a slot was inserted; zero when all six slots are occupied.
 * @ghidraAddress USA: 0x800a6d58
 */
s32 ReserveRacerPickupSlot(RacerPhysicsStateCandidate *racer);

/** @ghidraAddress USA: 0x800a71a4 */
void UpdateRacerPhysicsAndControl(RacerPhysicsInput *input,
                                  s32 racerIndex,
                                  s32 callerRacerIndex,
                                  u32 previousButtons,
                                  RacerPhysicsInputMapping *mapping);

#endif
