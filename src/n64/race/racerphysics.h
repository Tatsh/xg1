#ifndef XG1_N64_RACERPHYSICS_H
#define XG1_N64_RACERPHYSICS_H

/**
 * @file
 * Racer physics state, controller bindings, handling parameters, and the per-update racer
 * physics and control routine with its tuning constants.
 */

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
/** Triangle particle pool of one racer, created at racer reset. */
typedef struct RacerTriangleParticleEmitter RacerTriangleParticleEmitter;

/** Controller input consumed by one racer physics update. */
typedef struct {
    u16 buttons; /*!< Pressed button bits, tested against RacerPhysicsInputMapping masks. */
    s8 stickX;   /*!< Horizontal stick deflection, clamped to -70 through 70 for steering. */
    s8 stickY;   /*!< Vertical stick deflection, clamped to -70 through 70 for pitch. */
} RacerPhysicsInput;

/** Button masks that bind controller buttons to racer actions, copied from a driver profile. */
typedef struct {
    u32 speedControlMask;    /*!< Accelerate button, accelerating the racer while pressed. */
    u32 secondaryActionMask; /*!< Slide button. Pressed, it cuts rear grip and doubles banking. */
    u32 cameraCycleMask;     /*!< Camera button. A press cycles cameraMode through 0, 3, and 1. */
    u32 forcedMovementButtonMask; /*!< Button raising longitudinal drag, or reversing slowly. */
    u32 boostButtonMask; /*!< Boost button. A press spends one charge below a strength of 0.1. */
    u32 primaryFireMask; /*!< Primary weapon button, read by the weapon controls. */
    u32 weaponFireMask;  /*!< Collected weapon fire button, set by the AI when it fires. */
    u32 racerLabelDisplayMask; /*!< Button showing every racer label while pressed, at 0x1c. */
    u32 unrecoveredActionBindings[1]; /*!< Unrecovered binding word at 0x20, copied by value. */
} RacerPhysicsInputMapping;

/**
 * Button bindings of each local player, copied from the entrant profiles at race initialisation.
 *
 * @ghidraAddress USA: 0x800956d8
 */
extern RacerPhysicsInputMapping g_adRacerInputMappings[4];

/** Track-path probe of a racer with its race ranking. */
typedef struct {
    TrackPathProbeCandidate path; /*!< Paired path samples locating the racer on the track. */
    s32 unrecoveredTrackState[2]; /*!< Reset-only words at 0xa4; semantic recovery is unfinished. */
    s32 racePosition;             /*!< Race position from 1, read by the HUD and the AI. */
    s32 lapProgressOrderIndex;    /*!< Index of the racer in g_anLapProgressRacerOrder, at 0xb0. */
    s32 aiPassSide; /*!< AI passing side of the racer ahead, -1 or 1, or 0 undecided, at 0xb4. */
    u8 unrecoveredProbeTail[4]; /*!< Unrecovered bytes at 0xb8, not read or written in C. */
} RacerTrackProbeCandidate;

/** Handling parameters of one vehicle, shared by every racer that drives it. */
struct RacerPhysicsVehicleParametersCandidate {
    f32 acceleration;     /*!< Acceleration per update, multiplied by one plus boost strength. */
    f32 longitudinalDrag; /*!< Drag on forward velocity, scaled by g_afContactLongitudinalDrag. */
    f32 directionResponseSpeedOffset;  /*!< Speed offset of the heading response to the chassis. */
    f32 directionResponseSpeedDivisor; /*!< Divisor of the heading response, clamped 0.3..0.83. */
    u8 unrecoveredHandlingParameters[4]; /*!< Unrecovered bytes at 0x10, not read in C. */
    f32 lateralFriction; /*!< Fraction of lateral endpoint velocity removed per update, at 0x14. */
    s32 primaryWeaponType; /*!< Initial primary weapon code copied to the racer, at 0x18. */
    s32 unrecoveredGripParameters[1]; /*!< Copied to track reset storage; meaning unfinished. */
    s32 vehicleIndex;    /*!< Index of the vehicle model, impact, and sound tables, at 0x20. */
    f32 collisionWeight; /*!< Weight dividing a racer collision correction between two racers. */
};

/**
 * Display lists, texture, and dimensions of a racer model asset.
 *
 * Incomplete model prefix; allocation and array strides require the full asset record.
 */
typedef struct {
    Gfx *secondaryChassisDisplayList; /*!< Display list of the secondary chassis part. */
    Gfx *frontChassisDisplayList;     /*!< Display list of the front chassis part. */
    Gfx *rearHighDetailDisplayList;   /*!< Rear display list at high model detail. */
    Gfx *rearLowDetailDisplayList;    /*!< Rear display list at low model detail. */
    u16 *palette;                     /*!< Palette of the animated texture, or null. */
    u8 *animatedTexture;              /*!< 16-bit RGBA frames of the animated texture. */
    f32 chassisOrigins[2][3];         /*!< Model-space chassis endpoint origins, at 0x18. */
    f32 movementProbeRadius; /*!< Sweep radius of the movement probe and front model height. */
    f32 rearRenderHeight;    /*!< Rear model height along the up vector, at 0x34. */
} RacerPhysicsModelCandidate;

/** Physics, race, weapon, and effect state of one racer. */
typedef struct RacerPhysicsStateCandidate {
    f32 position[3];                  /*!< World position, the midpoint of the chassis endpoints. */
    u8 unknown[0x24];                 /*!< Unrecovered bytes at 0xc, not read or written in C. */
    Mtx cameraOrientation;            /*!< Follow camera orientation matrix, at 0x30. */
    u8 unrecoveredRenderState[0x180]; /*!< Unrecovered bytes at 0x70, not read or written in C. */
    RacerPhysicsModelCandidate *pModelRoot; /*!< Model asset shared by racers of one vehicle. */
    u8 unrecoveredModelState[0x64];   /*!< Unrecovered bytes at 0x1f4, not read or written in C. */
    f32 velocity[3];                  /*!< Front endpoint velocity per update, at 0x258. */
    f32 previousVelocity[3];          /*!< Rear endpoint velocity per update, at 0x264. */
    f32 chassisEndpoints[2][3];       /*!< Front and rear chassis endpoints in world space. */
    f32 secondaryChassisPoints[2][3]; /*!< Sprung points above the endpoints, at 0x288. */
    f32 secondaryPointVelocities[2][3]; /*!< Per-update secondary point movement, at 0x2a0. */
    f32 upVector[3];                    /*!< Unit up vector, path up plus the banking offset. */
    f32 upVectorOffset[3];              /*!< Banking offset added to the path up, at 0x2c4. */
    f32 forwardDirection[3];            /*!< Unit heading turned by steering, at 0x2d0. */
    f32 lateralDirection[3];            /*!< Unit cross product of aim direction and up vector. */
    u8 unrecoveredSteeringState[4];     /*!< Unrecovered bytes at 0x2e8, not read in C. */
    f32 collisionExtent;         /*!< Chassis length, at 0x2ec; 0.4 of it is collision radius. */
    f32 unrecoveredSizeState[3]; /*!< Reset-only floats at 0x2f0; meaning unfinished. */
    f32 forwardSpeed;            /*!< Target speed, at 0x2fc, following the velocity length. */
    RacerPhysicsVehicleParametersCandidate *vehicleParameters; /*!< Handling, at 0x300. */
    RacerMovementContactCandidate rearTrackContact;  /*!< Rear endpoint probe result, at 0x304. */
    RacerMovementContactCandidate frontTrackContact; /*!< Front endpoint probe result, at 0x324. */
    s32 unrecoveredSecondProbeState[1]; /*!< Reset-only word at 0x344; semantics unfinished. */
    PairedLightingState lighting;       /*!< Model lighting per matrix bank, at 0x348. */
    GravityVectorCandidate gravity;     /*!< Gravity from the track path probe, at 0x448. */
    u8 unrecoveredGravityState[8];      /*!< Unrecovered bytes at 0x458, not read in C. */
    s32 cameraMode;                     /*!< Camera mode 0, 1 (first person), or 3, at 0x460. */
    s32 lastLapStartTick;   /*!< Tick of the last lap crossing, or -1 before timing, at 0x464. */
    s32 lapCrossingBalance; /*!< Forward minus backward lap crossings, at 0x468. */
    s32 lastLapTicks;       /*!< Duration of the last completed lap in ticks, at 0x46c. */
    s32 lapTicks[5];        /*!< Five lap durations in ticks, or -1 before timing, at 0x470. */
    s32 score;              /*!< Current racer score at offset 0x484. */
    u32 raceEventFlags;     /*!< Race event bits, such as RACER_EVENT_BOOST_ACTIVATED, at 0x488. */
    s32 lastScoreDropTick;  /*!< Tick of the last successful dropped-score allocation, at 0x48c. */
    s32 overtakeCount;      /*!< Overtakes counted by the ranking update, at 0x490. */
    f32 boostStrength;      /*!< Boost added to the acceleration multiplier, at 0x494. */
    s32 availableBoostCharges;   /*!< Unspent boost charges, at 0x498. */
    s32 boostTimerCount;         /*!< Number of entries in use in boostTimers, at 0x49c. */
    s16 boostTimers[6];          /*!< Boost charge countdowns in ticks, or -1 idle, at 0x4a0. */
    s32 inputEffectFrames;       /*!< Updates without lateral friction after a hit, at 0x4ac. */
    s32 impactPending;           /*!< Non-zero until the impact effect handles a hit, at 0x4b0. */
    f32 impactDirection[3];      /*!< Direction of the last hit, at 0x4b4. */
    s32 activeFieldMode;         /*!< Active field from the RACER_FIELD constants, at 0x4c0. */
    f32 health;                  /*!< Health, clamped at zero by damage, at 0x4c4. */
    s32 primaryWeaponType;       /*!< Primary weapon code from the vehicle, at 0x4c8. */
    f32 weaponEnergy;            /*!< Primary weapon energy, restored to 100 each lap, at 0x4cc. */
    f32 primaryWeaponCooldown;   /*!< Remaining primary weapon cooldown, at 0x4d0. */
    s32 primaryWeaponBarrelSide; /*!< Barrel of the next primary shot, 0 or 1, at 0x4d4. */
    s32 nWeaponCode;             /*!< Code of the equipped collected weapon, at 0x4d8. */
    s32 remainingWeaponShots;    /*!< Shots remaining in the equipped weapon, at 0x4dc. */
    u8 unknownWeaponState[4];    /*!< Unrecovered bytes at 0x4e0, not read or written in C. */
    f32 weaponAimDirection[3];   /*!< Unit axis from the rear to the front endpoint, at 0x4e4. */
    s32 nPendingWeapon;          /*!< Weapon code awaiting the controller, or -1, at 0x4f0. */
    s32 weaponFireEvent;         /*!< Shot number fired, or the final-shot event, at 0x4f4. */
    f32 weaponMountPositions[RACER_WEAPON_MOUNT_COUNT][3];   /*!< Mount world positions, 0x4f8. */
    struct RacerWeaponControllerCandidate *weaponController; /*!< Weapon controller, at 0x534. */
    RacerTriangleParticleEmitter *particleEmitter; /*!< Movement particle pool, at 0x538. */
    f32 frameDisplacement[3]; /*!< Front endpoint movement in the last update, at 0x53c. */
    RacerTrackProbeCandidate trackProbe; /*!< Track path probe and ranking, at 0x548. */
    s32 finishState;                     /*!< Non-zero once the racer has finished, at 0x604. */
    s32 finishPosition;                  /*!< Finishing order from 1, at 0x608. */
    s32 finishLapTicks;                  /*!< Ticks from the last lap start to finish, at 0x60c. */
    s32 cachedHudSpeed;                  /*!< Speed last drawn by the HUD, at 0x610. */
    s32 cachedHudHealth;                 /*!< Health last drawn by the HUD, at 0x614. */
    RacerMovementContactCandidate cachedFrontTrackContact; /*!< Last front contact, at 0x618. */
    RacerMovementContactCandidate cachedRearTrackContact;  /*!< Last rear contact, at 0x638. */
    s32 frontContactFrames;   /*!< Probe updates remaining to reuse the front contact, at 0x658. */
    s32 rearContactFrames;    /*!< Probe updates remaining to reuse the rear contact, at 0x65c. */
    s32 storedPortalProgress; /*!< Portal return progress or a PORTAL_RETURN value, at 0x660. */
    s32 requestedWeaponSoundCode;           /*!< Requested weapon sound code, or -1, at 0x664. */
    s32 sustainedWeaponSoundCode;           /*!< Queued sustained sound code, or -1, at 0x668. */
    s32 lastRateLimitedSoundTick;           /*!< Tick of the last rate-limited sound, at 0x66c. */
    s32 nearbyPickupCount;                  /*!< Number of entries in nearbyPickups, at 0x670. */
    f32 nearbyPickupDistances[4];           /*!< Distances of the nearby pickups, at 0x674. */
    TrackPickupCandidate *nearbyPickups[4]; /*!< Up to four nearest pickups, at 0x684. */
    f32 lastFrontProbePosition[3];          /*!< Front endpoint at the last probe, at 0x694. */
    f32 lastRearProbePosition[3];           /*!< Rear endpoint at the last probe, at 0x6a0. */
    f32 screenFlashIntensity;               /*!< Screen flash intensity, at 0x6ac. */
    f32 screenFlashDelayFrames;             /*!< Frames before the screen flash decays, at 0x6b0. */
    u8 screenFlashColor[4];                 /*!< RGBA screen flash colour, at 0x6b4. */
    f32 steeringDisruption;     /*!< Steering noise, decreasing by one per update, at 0x6b8. */
    s32 transparency;           /*!< Cloak transparency from 0 through 255, at 0x6bc. */
    s32 aiWeaponCooldownFrames; /*!< AI weapon cooldown in updates, at 0x6c0. */
    s32 soundRacerIndex;        /*!< Local player and listener index, at 0x6c4. */
    s32 velocityInitialized;    /*!< Non-zero after the first moving update, at 0x6c8. */
    struct RaceViewportCameraCandidate *camera; /*!< Follow camera, or null, at 0x6cc. */
    s32 finishMovementFlag; /*!< Non-zero to exclude the racer from collisions, at 0x6d0. */
    s32 racerContactFlag;   /*!< Set when another racer overlaps, at 0x6d4. */
    s32 recoveryPortalFlag; /*!< Non-zero while a recovery portal pair is in use, at 0x6d8. */
    s32 unrecoveredControlTail[1]; /*!< Reset-only word at 0x6dc; meaning unfinished. */
    f32 travelPhase;               /*!< Travel distance wrapped at 65536, at 0x6e0. */
    f32 travelPhaseStep;           /*!< Travel distance of the last update, at 0x6e4. */
    f32 modelHeightOffset[3];      /*!< Model offset scaled by the rear render height, at 0x6e8. */
    s32 aiWeaponDelayFrames;       /*!< Updates before the AI may fire again, at 0x6f4. */
    s32 controlMode;               /*!< Control from the RACER_CONTROL constants, at 0x6f8. */
    u8 unrecoveredFinishState[8];  /*!< Unrecovered bytes at 0x6fc; the first word is reset. */
    f32 damageScale; /*!< Incoming damage multiplier at 0x704, applied before health subtraction. */
    f32 primaryWeaponEnergyScale;      /*!< Energy cost multiplier of primary fire, at 0x708. */
    f32 chaseLongitudinalCorrection;   /*!< Chase control path offset along the track, at 0x70c. */
    f32 chaseLateralCorrection;        /*!< Chase control path offset across the track, at 0x710. */
    s16 effectsInitialized;            /*!< Non-zero once the racer effects exist, at 0x714. */
    u8 unrecoveredChaseControlTail[2]; /*!< Unrecovered bytes at 0x716, not read in C. */
    s32 recoveryState;                 /*!< Recovery from the RACER_RECOVERY constants, at 0x718. */
    struct SixRacerChaseFormationState *chaseFormation; /*!< Chase formation, at 0x71c. */
    s32 chaseMemberIndex; /*!< Member index in the chase formation, at 0x720. */
    CameraFacingSceneBillboard *raceMarkerBillboard; /*!< Race marker, or null, at 0x724. */
    s32 recordNotificationFrames;    /*!< Frames remaining of the lap record notice, at 0x728. */
    s32 lapNotificationFrames;       /*!< Frames remaining of the lap time notice, at 0x72c. */
    f32 finishDriftDirection[3];     /*!< Unit drift direction after finishing, at 0x730. */
    f32 finishTurnAxis[3];           /*!< Axis bending the finish drift, at 0x73c. */
    f32 finishDriftSpeed;            /*!< Finish drift speed, easing towards 150, at 0x748. */
    s32 finishDriftFrames;           /*!< Remaining finish drift updates, from 480, at 0x74c. */
    s32 finishMotionFlag;            /*!< Set after finishing or detaching, at 0x750. */
    s32 lastProjectileLaunchTick;    /*!< Tick of the last projectile launch, or -1, at 0x754. */
    s32 lastHitTick;                 /*!< Tick of the last damaging hit, at 0x758. */
    s32 impactFlashFrames;           /*!< Frames remaining of the impact flash, at 0x75c. */
    s32 weaponActiveFrames;          /*!< Weapon activity counter for the HUD, at 0x760. */
    s32 weaponActivityFrames;        /*!< Frames remaining of the weapon HUD highlight, at 0x764. */
    s32 aiPrimaryFireDecisionFrames; /*!< Updates to the next AI primary fire choice, at 0x768. */
    s32 aiPrimaryFireEnabled;        /*!< Non-zero while the AI uses primary fire, at 0x76c. */
} RacerPhysicsStateCandidate;

/**
 * Physics state of every racer, local players first.
 *
 * @ghidraAddress USA: 0x80163130
 */
extern RacerPhysicsStateCandidate g_adRacerPhysicsStates[];
/**
 * Zero before racers may move. While zero, the physics update replaces the input with
 * generated buttons and ramps forwardSpeed from the accelerate button.
 *
 * @ghidraAddress USA: 0x80167668
 */
extern s32 g_nRacerMovementMode;
/**
 * Race option bits, such as RACER_OPTION_UNLIMITED_BOOST. Bit 0x100 forces the slide button on.
 *
 * @ghidraAddress USA: 0x80095f68
 */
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

/** Prefix of the race configuration with its mode, record track, and entrant profiles. */
typedef struct {
    s32 mode;               /*!< Race mode from the RACE_CONFIGURATION mode constants. */
    s32 recordTrackIndex;   /*!< Index into g_adPhysicsTrackRecords of the selected track. */
    u8 unrecovered08[0x14]; /*!< Unrecovered bytes at 0x8, not read or written in C. */
    struct ResultsDriverProfilePrefixCandidate *entrantProfiles[8]; /*!< Profile per grid slot. */
} RacerRaceConfigurationCandidate;

/**
 * Non-zero on tracks from RACE_SESSION_FIRST_NON_RACING_TRACK onwards. It disables finishing,
 * distance recovery, and heading correction towards the path, and halves damage.
 *
 * @ghidraAddress USA: 0x801771b8
 */
extern s32 g_nFinishDetectionDisabled;
/**
 * Saved local-player count used for human-racer selection and projectile tracking sound.
 * Zero selects demo viewport handling during race initialisation.
 * @ghidraAddress USA: 0x80168814
 */
extern s32 g_nRaceLocalPlayerCount;
/**
 * Race configuration read by race initialisation, physics, effects, and the frontend.
 *
 * @ghidraAddress USA: 0x801687a4
 */
extern RacerRaceConfigurationCandidate g_sPhysicsRaceConfiguration;
/**
 * Record and unlock state of each track, indexed by the configured record track.
 *
 * @ghidraAddress USA: 0x801676e0
 */
extern RacerTrackRecordCandidate g_adPhysicsTrackRecords[];
/** Lap weapon energy reset. */
#define LAP_WEAPON_ENERGY_RESET 100.0f
/**
 * Pressed buttons of the racer most recently updated by the physics routine.
 *
 * @ghidraAddress USA: 0x80106eb8
 */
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

/**
 * Difficulty parameters of AI acceleration and weapon timing.
 *
 * Incomplete race setup prefix; extend before allocating or traversing setup records.
 */
typedef struct {
    f32 distanceResponse;        /*!< Acceleration gain per progress unit of a gap above 600. */
    s32 aiFireSuppressionChance; /*!< Chance in 256 that the AI withholds fire at a human. */
    s32 aiFireDelayFrames;       /*!< AI weapon delay in updates after withholding fire. */
    f32 fasterNeighborResponse;  /*!< Gain while no more than 20 faster than a human ahead. */
    f32 slowerNeighborResponse;  /*!< Reduction while faster than a human behind. */
} RacerNeighborResponseCandidate;

/**
 * Neighbour response of the selected race difficulty.
 *
 * @ghidraAddress USA: 0x80169ad8
 */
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
/**
 * Index of the loaded race track, copied from the selected track at race initialisation.
 *
 * @ghidraAddress USA: 0x80095688
 */
extern s32 g_nLoadedRaceTrackIndex;
/** Rear velocity response while the slide button is pressed. */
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
/**
 * Longitudinal drag multiplier for each front contact kind.
 *
 * @ghidraAddress USA: 0x80106e38
 */
extern const f32 g_afContactLongitudinalDrag[];
/**
 * Grip multiplier of lateral and forward velocity for each contact kind.
 *
 * @ghidraAddress USA: 0x80106df8
 */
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
/** Positive lateral speed threshold of a slide with the slide button pressed. */
#define HELD_SLIDE_POSITIVE_THRESHOLD 2.0f
/** Negative lateral speed threshold of a slide with the slide button pressed. */
#define HELD_SLIDE_NEGATIVE_THRESHOLD (-2.0f)
/** Slide positive threshold. */
#define SLIDE_POSITIVE_THRESHOLD 1.5
/** Slide negative threshold. */
#define SLIDE_NEGATIVE_THRESHOLD (-1.5)
/** Lateral grip scale while the slide button is pressed. */
#define HELD_LATERAL_FRICTION_SCALE 0.7
/**
 * Race-wide acceleration multiplier applied while the accelerate button is pressed. Its writer is
 * not recovered in C.
 *
 * @ghidraAddress USA: 0x80167c20
 */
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

/** Collision, lap, AI response, boost, option, and movement particle constants. */
enum {
    RACER_COLLISION_INPUT_EFFECT_FRAMES = 20, /*!< Grip loss updates split by collision weight. */
    RACER_COLLISION_SOUND_INTERVAL = 15,      /*!< Minimum ticks between collision sounds. */
    RACER_COLLISION_SOUND = 7,                /*!< Sound sample of a racer collision. */
    RACER_COLLISION_SOUND_SCALE = 4096,       /*!< Collision volume per unit of overlap. */
    RACER_LAP_PROGRESS_PERIOD = 65536,        /*!< Path progress units in one lap. */
    RACER_GAP_RESPONSE_START = 600,        /*!< Gap to the racer ahead before the AI speeds up. */
    RACER_NEIGHBOR_RESPONSE_RANGE = 1000,  /*!< Progress range of the neighbour responses. */
    RACER_ALTERNATE_MOVEMENT_SCENE = 17,   /*!< Track with slide handling despite no finishing. */
    RACER_BOOST_CHARGE_TIMER = 360,        /*!< Countdown in ticks of a spent boost charge. */
    RACER_CONTACT_PERSISTENCE_FRAMES = 10, /*!< Probe updates that reuse a lost contact. */
    RACER_EVENT_BOOST_ACTIVATED = 1,       /*!< Race event bit of a boost activation. */
    RACER_OPTION_UNLIMITED_BOOST = 0x800,  /*!< Option bit that stops boosts spending charges. */
    RACER_OPTION_INCREASED_ACCELERATION = 0x200, /*!< Option bit multiplying acceleration by 1.5. */
    RACER_MOVEMENT_EFFECT_NONE = 0,              /*!< No movement particles. */
    RACER_MOVEMENT_EFFECT_HELD_SLIDE = 1, /*!< Particles of a slide with the button pressed. */
    RACER_MOVEMENT_EFFECT_SLIDE,          /*!< Particles of a slide without the button. */
    RACER_MOVEMENT_EFFECT_BOOST           /*!< Particles of an active boost. */
};

/** Recovery states, the recovery contact bit, and the movement particle angle range. */
enum {
    RACER_RECOVERY_IDLE,                       /*!< No recovery in progress. */
    RACER_RECOVERY_ACTIVE,                     /*!< Recovery portal pair in use. */
    RACER_RECOVERY_COMPLETE,                   /*!< Portal transit finished the recovery. */
    RACER_RECOVERY_REQUESTED,                  /*!< Recovery requested by a recovery portal. */
    RACER_CONTACT_MASK_RECOVERY_PORTAL = 0x10, /*!< Contact kind bit that starts recovery. */
    RACER_PARTICLE_RANDOM_RANGE = 10,          /*!< Range of the random particle angle. */
    RACER_PARTICLE_RANDOM_CENTER = 5 /*!< Offset centring the random particle angle on zero. */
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
/**
 * Move the follow camera of a racer for its camera mode.
 *
 * @param camera Camera to move, following its racer.
 * @param reset Non-zero to place the eye without smoothing and clear its velocity.
 * @ghidraAddress USA: 0x800a2e38
 */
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
 * Existing timers shift toward the tail. A full queue is not modified.
 * @param racer Writable racer with a valid boost-timer count from zero through six.
 * @return One when a slot was inserted; zero when all six slots are occupied.
 * @ghidraAddress USA: 0x800a6d58
 */
s32 ReserveRacerPickupSlot(RacerPhysicsStateCandidate *racer);

/**
 * Advance one racer by one simulation update. The routine handles lap timing, finishing, racer
 * collisions, track probes, steering, drag, acceleration, boost, recovery, and movement particles.
 *
 * @param input Input of the racer. The slide option may set its slide button.
 * @param racerIndex Index of the racer in g_adRacerPhysicsStates.
 * @param callerRacerIndex Unused.
 * @param previousButtons Pressed buttons of the previous update, for press detection.
 * @param mapping Button bindings of the racer.
 * @ghidraAddress USA: 0x800a71a4
 */
void UpdateRacerPhysicsAndControl(RacerPhysicsInput *input,
                                  s32 racerIndex,
                                  s32 callerRacerIndex,
                                  u32 previousButtons,
                                  RacerPhysicsInputMapping *mapping);

#endif
