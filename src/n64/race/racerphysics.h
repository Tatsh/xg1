#ifndef XG1_N64_RACERPHYSICS_H
#define XG1_N64_RACERPHYSICS_H

#include "common/random.h"
#include "common/vector.h"
#include "math.h"
#include "n64/audio/spatialsound.h"
#include "n64/graphics/matrix.h"
#include "n64/race/racer.h"
#include "n64/race/racerrankings.h"
#include "n64/results/finishranking.h"
#include "n64/save/trackrecords.h"
#include "n64/scene/scene.h"
#include "n64/track/pathresolve.h"
#include "n64/track/recoveryportal.h"
#include "n64/track/trackpath.h"

struct RaceViewportCameraCandidate;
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
    s32 aiWeaponCooldownFrames;                 /* +0x6c0 */
    s32 soundRacerIndex;                        /* +0x6c4 */
    s32 velocityInitialized;                    /* +0x6c8 */
    struct RaceViewportCameraCandidate *camera; /* +0x6cc */
    s32 finishMovementFlag;                     /* +0x6d0 */
    s32 racerContactFlag;                       /* +0x6d4 */
    s32 recoveryPortalFlag;                     /* +0x6d8 */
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
/** Input speed target. */
#define INPUT_SPEED_TARGET 110.0f
/** Input speed rise limit. */
#define INPUT_SPEED_RISE_LIMIT 2.0f
/** Input speed rise factor. */
#define INPUT_SPEED_RISE_FACTOR 0.1
/** Input speed fall limit. */
#define INPUT_SPEED_FALL_LIMIT 1.0f
/** Input speed fall factor. */
#define INPUT_SPEED_FALL_FACTOR 0.1
/** Initial velocity speed limit. */
#define INITIAL_VELOCITY_SPEED_LIMIT 100.0f
/** Initial velocity scale. */
#define INITIAL_VELOCITY_SCALE 0.33333334f
/** Finish direction turn factor. */
#define FINISH_DIRECTION_TURN_FACTOR 0.002
/** Finish drift target. */
#define FINISH_DRIFT_TARGET 150.0f
/** Finish drift response. */
#define FINISH_DRIFT_RESPONSE 0.1

typedef struct {
    s32 mode;
    s32 recordTrackIndex;
    u8 unrecovered08[0x14];
    struct ResultsDriverProfilePrefixCandidate *entrantProfiles[8];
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
/** Lap weapon energy reset. */
#define LAP_WEAPON_ENERGY_RESET 100.0f
/** @ghidraAddress USA: 0x80106eb8 */
extern u32 g_dwLastRacerInputButtons;
/** Steering disruption scale. */
#define STEERING_DISRUPTION_SCALE 0.004166667f
/** Steering disruption base. */
#define STEERING_DISRUPTION_BASE 1.0f
/** Steering minimum. */
#define STEERING_MINIMUM (-70.0f)
/** Steering maximum. */
#define STEERING_MAXIMUM 70.0f
/** Steering normalization scale. */
#define STEERING_NORMALIZATION_SCALE 0.014285714f
/** Steering curve weight. */
#define STEERING_CURVE_WEIGHT 0.5
/** Racer proximity base. */
#define RACER_PROXIMITY_BASE 1.0f
/** Racer collision extent scale. */
#define RACER_COLLISION_EXTENT_SCALE 0.4
/** Collision weight complement double. */
#define COLLISION_WEIGHT_COMPLEMENT_DOUBLE 1.0
/** Collision weight complement. */
#define COLLISION_WEIGHT_COMPLEMENT 1.0f
/** Collision sound limit test. */
#define COLLISION_SOUND_LIMIT_TEST 65536.0f
/** Collision sound limit value. */
#define COLLISION_SOUND_LIMIT_VALUE 65536.0f
/** Collision sound clamp test. */
#define COLLISION_SOUND_CLAMP_TEST 65536.0f
/** Collision sound clamp value. */
#define COLLISION_SOUND_CLAMP_VALUE 65536.0f
/** Racer proximity scale. */
#define RACER_PROXIMITY_SCALE 30.0f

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
/** Racer gap response scale. */
#define RACER_GAP_RESPONSE_SCALE 0.000125
/** Faster neighbor speed margin. */
#define FASTER_NEIGHBOR_SPEED_MARGIN 20.0f
/** Slower neighbor speed margin. */
#define SLOWER_NEIGHBOR_SPEED_MARGIN 20.0f
/** Chassis alignment minimum. */
#define CHASSIS_ALIGNMENT_MINIMUM (-0.3)
/** Chassis alignment lower correction. */
#define CHASSIS_ALIGNMENT_LOWER_CORRECTION 0.3
/** Chassis alignment maximum. */
#define CHASSIS_ALIGNMENT_MAXIMUM 0.3
/** @ghidraAddress USA: 0x80095688 */
extern s32 g_nLoadedRaceTrackIndex;
/** Rear movement held response. */
#define REAR_MOVEMENT_HELD_RESPONSE 0.8
/** Rear movement alternate response. */
#define REAR_MOVEMENT_ALTERNATE_RESPONSE 0.86
/** Rear movement default response. */
#define REAR_MOVEMENT_DEFAULT_RESPONSE 0.7
/** Rear probe correction limit scale. */
#define REAR_PROBE_CORRECTION_LIMIT_SCALE 3.0f
/** Track crossing velocity scale. */
#define TRACK_CROSSING_VELOCITY_SCALE 4.0f
/** Direction response maximum test. */
#define DIRECTION_RESPONSE_MAXIMUM_TEST 0.83
/** Direction response maximum. */
#define DIRECTION_RESPONSE_MAXIMUM 0.83f
/** Direction response minimum test. */
#define DIRECTION_RESPONSE_MINIMUM_TEST 0.3
/** Direction response minimum. */
#define DIRECTION_RESPONSE_MINIMUM 0.3f
/** Boost activation strength limit. */
#define BOOST_ACTIVATION_STRENGTH_LIMIT 0.1
/** Boost activation strength increase. */
#define BOOST_ACTIVATION_STRENGTH_INCREASE 1.2
/** Boost decay per frame. */
#define BOOST_DECAY_PER_FRAME 0.0033333333333333335
/** Contact rumble threshold. */
#define CONTACT_RUMBLE_THRESHOLD 20.0f
/** Default contact rumble threshold. */
#define DEFAULT_CONTACT_RUMBLE_THRESHOLD 12.0f
/** Contact rumble scale. */
#define CONTACT_RUMBLE_SCALE 0.5f
/** Contact rumble maximum. */
#define CONTACT_RUMBLE_MAXIMUM 32.0f
/** Contact rumble minimum. */
#define CONTACT_RUMBLE_MINIMUM 1.0f
/** Contact sound impact maximum. */
#define CONTACT_SOUND_IMPACT_MAXIMUM 64.0f
/** Alternate contact sound threshold. */
#define ALTERNATE_CONTACT_SOUND_THRESHOLD 8.0f
/** Alternate contact sound scale. */
#define ALTERNATE_CONTACT_SOUND_SCALE 32768.0
/** Alternate contact sound maximum. */
#define ALTERNATE_CONTACT_SOUND_MAXIMUM 65536.0
/** Default contact sound threshold. */
#define DEFAULT_CONTACT_SOUND_THRESHOLD 12.0f
/** Default contact sound scale. */
#define DEFAULT_CONTACT_SOUND_SCALE 32768.0
/** Default contact sound maximum. */
#define DEFAULT_CONTACT_SOUND_MAXIMUM 65536.0
/** Steering speed reference. */
#define STEERING_SPEED_REFERENCE 30.0f
/** Steering low speed scale. */
#define STEERING_LOW_SPEED_SCALE 0.05f
/** Steering base scale. */
#define STEERING_BASE_SCALE 1.0f
/** Steering angle scale. */
#define STEERING_ANGLE_SCALE 0.11
/** Track direction projection minimum. */
#define TRACK_DIRECTION_PROJECTION_MINIMUM 0.3
/** Track direction nudge. */
#define TRACK_DIRECTION_NUDGE 5.0f
/** Negative track side nudge. */
#define NEGATIVE_TRACK_SIDE_NUDGE 1.0f
/** Positive track side nudge. */
#define POSITIVE_TRACK_SIDE_NUDGE (-1.0f)
/** @ghidraAddress USA: 0x80106e38 */
extern const f32 g_afContactLongitudinalDrag[];
/** @ghidraAddress USA: 0x80106df8 */
extern const f32 g_afContactTraction[];
/** Low speed brake threshold. */
#define LOW_SPEED_BRAKE_THRESHOLD 10.0f
/** Low speed brake impulse. */
#define LOW_SPEED_BRAKE_IMPULSE 0.2
/** Brake speed reference. */
#define BRAKE_SPEED_REFERENCE 50.0f
/** High speed brake drag scale. */
#define HIGH_SPEED_BRAKE_DRAG_SCALE 3.0f
/** Low speed brake drag base. */
#define LOW_SPEED_BRAKE_DRAG_BASE 3.0f
/** Held slide positive threshold. */
#define HELD_SLIDE_POSITIVE_THRESHOLD 2.0f
/** Held slide negative threshold. */
#define HELD_SLIDE_NEGATIVE_THRESHOLD (-2.0f)
/** Slide positive threshold. */
#define SLIDE_POSITIVE_THRESHOLD 1.5
/** Slide negative threshold. */
#define SLIDE_NEGATIVE_THRESHOLD (-1.5)
/** Held lateral friction scale. */
#define HELD_LATERAL_FRICTION_SCALE 0.7
/** @ghidraAddress USA: 0x80167c20 */
extern f32 g_flAccelerationRaceScale;
/** Acceleration option scale. */
#define ACCELERATION_OPTION_SCALE 1.5
/** Acceleration speed gap threshold. */
#define ACCELERATION_SPEED_GAP_THRESHOLD 30.0f
/** Near target boost unit. */
#define NEAR_TARGET_BOOST_UNIT 1.0f
/** Near target acceleration scale. */
#define NEAR_TARGET_ACCELERATION_SCALE 0.7
/** Far target boost unit. */
#define FAR_TARGET_BOOST_UNIT 1.0f
/** Far target acceleration scale. */
#define FAR_TARGET_ACCELERATION_SCALE 0.7
/** Far target acceleration reduction. */
#define FAR_TARGET_ACCELERATION_REDUCTION 0.5
/** Bank response. */
#define BANK_RESPONSE 0.1
/** Rear contact parallel perturbation. */
#define REAR_CONTACT_PARALLEL_PERTURBATION 0.1
/** Airborne speed target. */
#define AIRBORNE_SPEED_TARGET 110.0f
/** Airborne speed rise factor. */
#define AIRBORNE_SPEED_RISE_FACTOR 0.01
/** Airborne speed decay. */
#define AIRBORNE_SPEED_DECAY 0.99
/** Ground speed snap positive. */
#define GROUND_SPEED_SNAP_POSITIVE 1.0f
/** Ground speed snap negative. */
#define GROUND_SPEED_SNAP_NEGATIVE (-1.0f)
/** Ground speed slow response threshold. */
#define GROUND_SPEED_SLOW_RESPONSE_THRESHOLD 20.0f
/** Ground speed slow response. */
#define GROUND_SPEED_SLOW_RESPONSE 0.02
/** Ground speed fast response. */
#define GROUND_SPEED_FAST_RESPONSE 0.1
/** Travel phase period. */
#define TRAVEL_PHASE_PERIOD 65536.0f
/** Pitch input minimum. */
#define PITCH_INPUT_MINIMUM (-70.0f)
/** Pitch input maximum. */
#define PITCH_INPUT_MAXIMUM 70.0f
/** Pitch input scale. */
#define PITCH_INPUT_SCALE 0.014285714f
/** Chassis position interpolation. */
#define CHASSIS_POSITION_INTERPOLATION 0.5f
/** Front pitch gravity scale. */
#define FRONT_PITCH_GRAVITY_SCALE 0.4
/** Rear pitch gravity scale. */
#define REAR_PITCH_GRAVITY_SCALE 0.3
/** Gravity unit. */
#define GRAVITY_UNIT 1.0
/** Steering disruption decay. */
#define STEERING_DISRUPTION_DECAY 1.0f
/** Secondary point minimum test. */
#define SECONDARY_POINT_MINIMUM_TEST (-1.8)
/** Rear secondary point minimum. */
#define REAR_SECONDARY_POINT_MINIMUM (-1.8f)
/** Secondary point maximum. */
#define SECONDARY_POINT_MAXIMUM 10.0f
/** Front secondary point minimum. */
#define FRONT_SECONDARY_POINT_MINIMUM (-1.8f)
/** Recovery track distance. */
#define RECOVERY_TRACK_DISTANCE 4000.0f
/** Particle direction perturbation. */
#define PARTICLE_DIRECTION_PERTURBATION 0.1
/** Particle rear offset. */
#define PARTICLE_REAR_OFFSET 20.0
/** Particle up velocity. */
#define PARTICLE_UP_VELOCITY 5.0
/** Particle gravity scale. */
#define PARTICLE_GRAVITY_SCALE 0.5f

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
void UpdateRacerFollowCamera(struct RaceViewportCameraCandidate *camera, s32 reset);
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
