#ifndef XG1_N64_WEAPONUPDATE_H
#define XG1_N64_WEAPONUPDATE_H

/**
 * @file
 * Racer and weapon controller views used by the weapon update, the weapon activation table, the
 * constants of the weapon controller phases, and the routines that deploy, fire, and release
 * racer weapons.
 */

#include "common/interpolate.h"
#include "common/random.h"
#include "gu.h"
#include "memory.h"
#include "n64/audio/sound.h"
#include "n64/race/racerphysics.h"
#include "n64/weapon/weaponrender_types.h"

/**
 * Racer state as read and written by the weapon update, with the layout of the racer physics
 * state from 0x0 through 0x76f.
 */
typedef struct {
    f32 position[3];  /*!< World-space racer origin at 0x0, between the two chassis endpoints. */
    u8 unknown[0x24]; /*!< Unrecovered bytes at 0xc; no reconstructed routine reads them. */
    Mtx cameraOrientation; /*!< Fixed-point racer orientation at 0x30, used to transform offsets. */
    u8 unrecoveredRenderState[0x180]; /*!< Unrecovered bytes at 0x70; no reader is recovered. */
    RacerPhysicsModelCandidate *pModelRoot; /*!< Chassis model of the vehicle, at 0x1f0. */
    u8 unrecoveredModelState[0x64];         /*!< Unrecovered bytes at 0x1f4; no reader is known. */
    f32 velocity[3];                        /*!< World-space velocity per update, at 0x258. */
    f32 previousVelocity[3];    /*!< Velocity of the preceding update, at 0x264, scaled by hits. */
    f32 chassisEndpoints[2][3]; /*!< Front and rear chassis points at 0x270, in world space. */
    f32 secondaryChassisPoints[2][3];   /*!< Second pair of chassis probe points, at 0x288. */
    f32 secondaryPointVelocities[2][3]; /*!< Velocities of the second chassis pair, at 0x2a0. */
    f32 upVector[3];                    /*!< Unit up direction of the chassis, at 0x2b8. */
    f32 upVectorOffset[3];   /*!< Banking offset eased towards the target up vector, at 0x2c4. */
    f32 forwardDirection[3]; /*!< Forward chassis direction, at 0x2d0. */
    f32 lateralDirection[3]; /*!< Sideways chassis direction, at 0x2dc. */
    u8 unrecoveredSteeringState[4]; /*!< Unrecovered bytes at 0x2e8; no reader is recovered. */
    f32 collisionExtent; /*!< Chassis length at 0x2ec, the divisor that normalises the forward
                            direction. */
    f32 unrecoveredSizeState[3]; /*!< Reset-only floats at 0x2f0; meaning unfinished. */
    f32 forwardSpeed;            /*!< Signed speed along the forward direction, at 0x2fc. */
    RacerPhysicsVehicleParametersCandidate
        *vehicleParameters; /*!< Handling and weapon parameters of the vehicle, at 0x300. */
    RacerMovementContactCandidate rearTrackContact;  /*!< Rear track contact, at 0x304. */
    RacerMovementContactCandidate frontTrackContact; /*!< Front track contact, at 0x324. */
    s32 unrecoveredSecondProbeState[1]; /*!< Reset-only word at 0x344; semantics unfinished. */
    PairedLightingState lighting;       /*!< Two-bank RSP lighting of the racer, at 0x348. */
    GravityVectorCandidate gravity;     /*!< Local gravity acceleration, at 0x448. */
    u8 unrecoveredGravityState[8];      /*!< Unrecovered bytes at 0x458; no reader is known. */
    s32 cameraMode;       /*!< Camera view mode at 0x460, where 1 is the weapon camera and 0 is the
                             value written on elimination. */
    s32 lastLapStartTick; /*!< Simulation tick of the start of the current lap, or -1, at 0x464. */
    s32 lapCrossingBalance; /*!< Net lap-line crossings at 0x468, raised by a negative lap delta
                               and lowered by a positive one. */
    s32 lastLapTicks;       /*!< Duration of the last completed lap in ticks, or -1, at 0x46c. */
    s32 lapTicks[5];        /*!< Five lap durations in ticks, or -1 before timing, at 0x470. */
    s32 score;              /*!< Current racer score, at 0x484. */
    u32 raceEventFlags;     /*!< Race event bits, such as RACER_WEAPON_FIRED_EVENT, at 0x488. */
    s32 lastScoreDropTick;  /*!< Tick of the last successful dropped-score allocation, at 0x48c. */
    s32 overtakeCount;      /*!< Number of overtakes in the race, at 0x490. */
    f32 boostStrength;      /*!< Boost strength at 0x494, reduced by a fixed decay per frame. */
    s32 availableBoostCharges; /*!< Boost charges not yet used, at 0x498. */
    s32 boostTimerCount;       /*!< Number of entries in the boost timers, at 0x49c. */
    s16 boostTimers[6];        /*!< Countdown of each boost charge, at 0x4a0. */
    s32 inputEffectFrames;     /*!< Frames of remaining input disruption after a hit, at 0x4ac. */
    s32 impactPending;      /*!< Nonzero while a damaging impact waits for a response, at 0x4b0. */
    f32 impactDirection[3]; /*!< Direction of the pending impact, at 0x4b4. */
    s32 activeFieldMode;    /*!< Active field mode at 0x4c0, such as RACER_FIELD_PROTECTIVE. */
    f32 health;            /*!< Health at 0x4c4, reduced by impact damage times the damage scale. */
    s32 primaryWeaponType; /*!< Primary weapon of the vehicle parameters, at 0x4c8. */
    f32 weaponEnergy;      /*!< Energy spent by primary weapon shots, at 0x4cc. */
    f32 primaryWeaponCooldown;   /*!< Cooldown before the next primary shot, zero when ready, at
                                    0x4d0. */
    s32 primaryWeaponBarrelSide; /*!< Barrel of the next primary shot, toggled per shot, at 0x4d4.
                                  */
    s32 nWeaponCode;             /*!< Current pickup weapon identifier, at 0x4d8. */
    s32 remainingWeaponShots;    /*!< Shots remaining for the pickup weapon, at 0x4dc. */
    f32 unrecoveredWeaponParameter; /*!< Activation table value copied at 0x4e0 when the weapon is
                                       ready; no reader is recovered. */
    f32 weaponAimDirection[3];      /*!< Unit firing direction of the pickup weapon, at 0x4e4. */
    s32 nPendingWeapon;             /*!< Weapon waiting to deploy, or -1, at 0x4f0. */
    s32 weaponFireEvent; /*!< Nonzero when a shot fires, set to the shot count or the final-shot
                            event, at 0x4f4. */
    f32 weaponMountPositions[RACER_WEAPON_MOUNT_COUNT][3]; /*!< Firing positions, at 0x4f8. */
    RacerWeaponControllerCandidate *weaponController;      /*!< Weapon controller, at 0x534. */
    RacerTriangleParticleEmitter *particleEmitter;         /*!< Movement particle pool, at 0x538. */
    f32 frameDisplacement[3];            /*!< World-space displacement of this update, at 0x53c. */
    RacerTrackProbeCandidate trackProbe; /*!< Track path probe and progress, at 0x548. */
    s32 finishState;     /*!< Nonzero once the racer finishes or is eliminated, at 0x604. */
    s32 finishPosition;  /*!< Finishing order from the finish records, at 0x608. */
    s32 finishLapTicks;  /*!< Ticks of the final lap, or -1, at 0x60c. */
    s32 cachedHudSpeed;  /*!< Speed shown by the HUD, at 0x610. */
    s32 cachedHudHealth; /*!< Health gauge value at 0x614, frozen once the racer finishes. */
    RacerMovementContactCandidate
        cachedFrontTrackContact; /*!< Saved copy of the front track contact, at 0x618. */
    RacerMovementContactCandidate
        cachedRearTrackContact; /*!< Saved copy of the rear track contact, at 0x638. */
    s32 frontContactFrames;     /*!< Frames of persistence of the front contact, at 0x658. */
    s32 rearContactFrames;      /*!< Frames of persistence of the rear contact, at 0x65c. */
    s32 storedPortalProgress; /*!< Track progress saved at a portal, or a portal code, at 0x660. */
    s32 requestedWeaponSoundCode; /*!< Requested weapon sound code, or -1, at 0x664. */
    s32 sustainedWeaponSoundCode; /*!< Queued sustained sound code, or -1, at 0x668. */
    s32 lastRateLimitedSoundTick; /*!< Simulation tick of the last rate-limited sound, at 0x66c. */
    s32 nearbyPickupCount;        /*!< Number of entries in the nearby pickups, at 0x670. */
    f32 nearbyPickupDistances[4]; /*!< Distances to the nearby pickups, at 0x674. */
    TrackPickupCandidate *nearbyPickups[4]; /*!< Up to four pickups near the racer, at 0x684. */
    f32 lastFrontProbePosition[3]; /*!< Front chassis point of the last movement probe, at 0x694. */
    f32 lastRearProbePosition[3];  /*!< Rear chassis point of the last movement probe, at 0x6a0. */
    f32 screenFlashIntensity;      /*!< Opacity weight of the screen flash, at 0x6ac. */
    f32 screenFlashDelayFrames;    /*!< Frames before the screen flash starts, at 0x6b0. */
    u8 screenFlashColor[4];        /*!< RGBA colour of the screen flash, at 0x6b4. */
    f32 steeringDisruption;        /*!< Decaying steering and HUD shake amount, at 0x6b8. */
    s32 transparency; /*!< Cloak opacity step from 0 to 255 at 0x6bc, nonzero while hidden. */
    s32 aiWeaponCooldownFrames; /*!< Frames before the AI may use a weapon again, at 0x6c0. */
    s32 soundRacerIndex;        /*!< Racer index used for sound and viewport lookups, at 0x6c4. */
    s32 velocityInitialized;    /*!< Nonzero once the velocity has been seeded, at 0x6c8. */
    RacerCameraState *camera;   /*!< Follow camera, or null without a viewport, at 0x6cc. */
    s32 finishMovementFlag; /*!< Nonzero after a finish, reposition, or portal move, at 0x6d0. */
    s32 racerContactFlag;   /*!< Nonzero after contact with another racer, at 0x6d4. */
    s32 recoveryPortalFlag; /*!< Nonzero while a recovery portal is active, at 0x6d8. */
    s32 unrecoveredControlTail[1]; /*!< Reset-only word at 0x6dc; meaning unfinished. */
    f32 travelPhase; /*!< Distance phase for scrolling textures, wrapped by a period, at 0x6e0. */
    f32 travelPhaseStep;          /*!< Per-update increase of the travel phase, at 0x6e4. */
    f32 modelHeightOffset[3];     /*!< Model offset scaled by the rear render height, at 0x6e8. */
    s32 aiWeaponDelayFrames;      /*!< Frames before the AI fires its pickup weapon, at 0x6f4. */
    s32 controlMode;              /*!< Control mode at 0x6f8, such as human, AI, or eliminated. */
    u8 unrecoveredFinishState[8]; /*!< Unrecovered bytes at 0x6fc; the first word is cleared when
                                     the race state is initialised. */
    f32 damageScale; /*!< Incoming damage multiplier at 0x704, applied before health subtraction. */
    f32 primaryWeaponEnergyScale;    /*!< Multiplier of the primary weapon energy cost, at 0x708. */
    f32 chaseLongitudinalCorrection; /*!< Chase formation correction along the track, at 0x70c. */
    f32 chaseLateralCorrection;      /*!< Chase formation correction across the track, at 0x710. */
    s16 effectsInitialized;          /*!< Nonzero once the racer effects exist, at 0x714. */
    u8 unrecoveredChaseControlTail[2]; /*!< Unrecovered bytes at 0x716; no reader is known. */
    s32 recoveryState;                 /*!< Track recovery state, at 0x718. */
    struct SixRacerChaseFormationState
        *chaseFormation;  /*!< Chase formation of the racer, or null, at 0x71c. */
    s32 chaseMemberIndex; /*!< Member index in the chase formation, at 0x720. */
    CameraFacingSceneBillboard *raceMarkerBillboard; /*!< Marker billboard, or null, at 0x724. */
    s32 recordNotificationFrames; /*!< Frames of the record notification, from 60, at 0x728. */
    s32 lapNotificationFrames;    /*!< Frames of the lap notification, from 120, at 0x72c. */
    f32 finishDriftDirection[3];  /*!< Direction of the drift after finishing, at 0x730. */
    f32 finishTurnAxis[3];        /*!< Axis that turns the finish drift direction, at 0x73c. */
    f32 finishDriftSpeed;         /*!< Speed of the finish drift, at 0x748. */
    s32 finishDriftFrames;        /*!< Frames of finish drift, from 480, at 0x74c. */
    s32 finishMotionFlag; /*!< Nonzero while scripted finish or detach motion runs, at 0x750. */
    s32 lastProjectileLaunchTick; /*!< Simulation tick of the last projectile launch, at 0x754. */
    s32 lastHitTick;              /*!< Simulation tick of the last hit taken, at 0x758. */
    s32 impactFlashFrames;        /*!< Frames of the health gauge impact flash, at 0x75c. */
    s32 weaponActiveFrames;       /*!< Weapon HUD rotation counter, raised by 10 per update of
                                     the release and detached phases, at 0x760. */
    s32 weaponActivityFrames;     /*!< Weapon HUD highlight frames, from 15, at 0x764. */
    s32 aiPrimaryFireDecisionFrames; /*!< Frames before the AI reconsiders primary fire, at 0x768.
                                      */
    s32 aiPrimaryFireEnabled; /*!< Nonzero when the AI may fire the primary weapon, at 0x76c. */
} WeaponUpdateRacerCandidate;

/** Overlapping per-weapon effect views of the weapon controller, beginning at offset 0x310. */
typedef union {
    /** Aimed direction view used by the speed siphon and the aimed weapons. */
    struct {
        u8 unrecoveredControl[0x2c]; /*!< Unrecovered bytes at 0x310; this view does not read
                                        them. */
        f32 direction[3];       /*!< Current aimed direction at 0x33c, eased towards a target. */
        f32 targetDirection[3]; /*!< Speed-siphon target direction at 0x348, copied from the aim
                                   direction of the racer when firing starts. */
    } aimed;                    /*!< Aimed-weapon view. */
    /** Rotating-beam view through its elapsed-frame counter. */
    struct {
        u8 unrecoveredControl[0x24]; /*!< Unrecovered bytes at 0x310; this view does not read
                                        them. */
        f32 elapsedFrames;           /*!< Frames elapsed in the rotating-beam release, at 0x334. */
    } rotatingBeam;                  /*!< Rotating-beam view. */
    /** Two sweeping beam branches, their impact flash, and their end positions. */
    struct {
        f32 lengthScale[2]; /*!< Length of each branch at 0x310, in units of 200 world units. */
        u8 unrecoveredBeamControl[0x14]; /*!< Unrecovered bytes at 0x318; no reader is known. */
        f32 impactFlashState[2]; /*!< Per-branch flash at 0x32c, 1 on a hit and 0 otherwise. */
        u8 unrecoveredImpactTiming[8]; /*!< Unrecovered bytes at 0x334; no reader is known. */
        f32 endPositions[2][3];        /*!< World-space end of each branch, at 0x33c. */
    } beam;                            /*!< Sweeping-beam view. */
    /** Launcher covers, per-slot states, and retraction offsets. */
    struct {
        f32 coverOffsets[2]; /*!< Offsets of the even and odd launcher covers, at 0x310. */
        s16 slotStates[10];  /*!< Launcher slot states at 0x318, of which the update walks eight. */
        f32 retractionOffsets[2]; /*!< Retraction of the even and odd launchers, at 0x32c. */
        f32 unrecoveredEmissionFrames[2]; /*!< Floats at 0x334 set to 10 when a launcher fires and
                                             cleared when its cover opens; no reader is known. */
    } launcher;                           /*!< Launcher view. */
} WeaponUpdateEffectCandidate;

/**
 * Weapon controller as read and written by the weapon update, with the 864-byte layout of the
 * racer weapon controller.
 */
typedef struct {
    RenderableSceneObjectCandidate renderable; /*!< Scene callbacks, position, list, and flags. */
    PairedLightingState lighting;      /*!< Two-bank RSP lighting with shared selection state. */
    WeaponUpdateRacerCandidate *racer; /*!< Racer that uses the weapon. */
    f32 deploymentOffset[3];           /*!< Deployment and detached origin relative to the racer. */
    f32 upVector[3];    /*!< Up direction eased towards the racer up vector and gravity. */
    f32 addedOffset[3]; /*!< Mount displacement eased towards a per-weapon up and forward target. */
    f32 detachmentVelocity[3]; /*!< Per-update displacement during detached motion. */
    s32 activeMountMask;       /*!< Bit per enabled firing mount. */
    s32 phase;                 /*!< Controller phase, such as WEAPON_UPDATE_DEPLOYING. */
    s32 weaponType;        /*!< Weapon identifier copied from the pending weapon of the racer. */
    s32 transitionWeight;  /*!< Fixed-point transition weight or frame countdown of the phase. */
    f32 motionOscillation; /*!< Sine displacement of the ready weapon, larger at low speed. */
    u32 motionOscillationAngle; /*!< Sine angle of the motion oscillation, in 65536 steps a turn. */
    f32 baseHingeAngle;         /*!< Base articulation angle in degrees. */
    f32 tipHingeAngle;          /*!< Tip articulation angle in degrees. */
    f32 secondaryTipHingeAngle; /*!< Additional tip angle used by multi-hinge weapon variants. */
    s32 updateHingeMatrices;    /*!< Nonzero requests rebuilding the cached hinge matrices. */
    f32 attachmentVerticalOffset;    /*!< Additional vertical attachment displacement. */
    f32 unrecoveredAttachmentWeight; /*!< Float at 0x188 raised from 0.01 to 2 while deploying and
                                        lowered afterwards; its consumer is unrecovered. */
    WeaponMountConfiguration *mountConfiguration; /*!< Mount configuration of the weapon type. */
    f32 matrices[5][4][4];              /*!< Cached model transforms used by weapon rendering. */
    LookAt reflections[2];              /*!< RSP reflection vectors for two graphics banks. */
    WeaponUpdateEffectCandidate effect; /*!< Overlapping per-weapon effect controls. */
    s32 soundEffectHandle; /*!< Sound-effect slot of the firing weapon, or -1 when none. */
    u8 unrecoveredTail[8]; /*!< Unrecovered bytes at 0x358; no reader is known. */
} WeaponUpdateControllerCandidate;

/** Model and ammunition of one weapon pickup type. */
typedef struct {
    Gfx *displayList;               /*!< Pickup and HUD model of the weapon. */
    s32 shotCount;                  /*!< Shots granted when the weapon is ready. */
    s32 unrecoveredWeaponParameter; /*!< Integer copied as a float to the racer at 0x4e0 when the
                                       weapon is ready; its meaning is unrecovered. */
} WeaponActivationConfigurationCandidate;

/** Maintain a tracked-source sound through the spatial lifecycle helper.
 * A null source supplies null position and velocity and nearest-listener selection.
 * The helper retains the request when it becomes inaudible.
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
/** Allocate and initialise a speed-siphon beam effect for a racer.
 * Copy the second chassis endpoint and weapon aim direction into the effect, install its
 * update and render callbacks, and start its lifetime and target-acquisition grace.
 * A failed combat-pool allocation does not modify the racer.
 * @param racer Readable firing racer whose weapon code selects the combat-effect pool kind.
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
 * @pre The active level and its relocated data root are initialised; the vectors satisfy
 * ResolveSegmentThroughTrackCollisionGrid's storage and geometry requirements.
 * @ghidraAddress USA: 0x800b16f0
 */
s32 ResolveCurrentTrackSegmentCollision(f32 start[3], f32 end[3], f32 normal[3]);

/** Size of the weapon activation table. */
enum {
    WEAPON_PICKUP_CONFIGURATION_COUNT = 56 /*!< Number of weapon activation entries. */
};
/**
 * Weapon activation entries indexed by weapon type, read for the pickup and HUD model and for the
 * shot count granted when a weapon is ready.
 *
 * @ghidraAddress USA: 0x80106b04
 */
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
/**
 * Constant 2.0, the initial tip hinge angle that deployment assigns to weapon type 33. The C
 * source writes the literal and does not read this declaration.
 *
 * @ghidraAddress USA: 0x8009cf9c
 */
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

/** Weapon controller phases, launcher slot states, sound codes, and integer update constants. */
enum {
    WEAPON_UPDATE_IDLE,      /*!< No weapon; a pending weapon starts deployment. */
    WEAPON_UPDATE_DEPLOYING, /*!< The weapon model moves from its deployment offset to the racer. */
    WEAPON_UPDATE_RETRACTING, /*!< Hinges move to their ready angles after deployment. */
    WEAPON_UPDATE_READY,      /*!< The weapon oscillates and waits for a fire event. */
    WEAPON_UPDATE_ACTIVE,     /*!< The weapon animates its release after firing. */
    WEAPON_UPDATE_DETACHED,   /*!< The released model moves away and falls, then returns to idle. */
    WEAPON_UPDATE_SWEEPING_BEAM,      /*!< Weapon type 4 sweeps two damaging beams. */
    WEAPON_UPDATE_LAUNCHING,          /*!< Weapon types 22 to 25 fire from their launcher slots. */
    WEAPON_UPDATE_OPPOSING_PRIMARY,   /*!< Weapon type 26 runs its timed firing phase. */
    WEAPON_UPDATE_OPPOSING_SECONDARY, /*!< Weapon type 27 runs its timed firing phase. */
    WEAPON_UPDATE_SPINNING,           /*!< Weapon type 2 runs its timed spinning phase. */
    WEAPON_UPDATE_CLOAKING, /*!< Weapon type 33 raises the racer transparency, then lowers it. */
    WEAPON_UPDATE_SPEED_SIPHON, /*!< Weapon type 28 eases its beam towards the target direction. */
    WEAPON_UPDATE_DEPLOY_WEIGHT_STEP = 384, /*!< Transition weight added per deployment update. */
    WEAPON_UPDATE_DEPLOY_WEIGHT_MAXIMUM = 32767, /*!< Transition weight that ends deployment. */
    WEAPON_UPDATE_RETRACTION_INTERPOLATION_WEIGHT =
        256, /*!< 4096-based weight easing the single-hinge base angle during retraction. */
    WEAPON_UPDATE_MOUNT_SLOT_COUNT = 8,    /*!< Launcher slots walked by the launching phase. */
    WEAPON_UPDATE_MOUNT_SLOT_INACTIVE = 5, /*!< Launcher slot state of a disabled or spent slot. */
    WEAPON_UPDATE_ACTIVITY_FRAMES = 15,    /*!< Weapon HUD highlight frames written on activity. */
    WEAPON_UPDATE_OSCILLATION_ANGLE_STEP = 455, /*!< Oscillation angle added per ready update. */
    WEAPON_UPDATE_ANGLE_MASK = 65535, /*!< Mask wrapping the oscillation angle to one turn. */
    WEAPON_UPDATE_FULL_TRANSITION_WEIGHT = 32768, /*!< Transition weight at the start of release
                                                     and detachment. */
    WEAPON_UPDATE_CLOAK_FADE_FRAMES = 128,        /*!< Remaining cloak frames below which opacity
                                                     returns. */
    WEAPON_UPDATE_CLOAK_OPACITY_STEP = 4,         /*!< Transparency change per cloak update. */
    WEAPON_UPDATE_CLOAK_MAXIMUM = 255,            /*!< Largest racer transparency during a cloak. */
    WEAPON_UPDATE_LAUNCH_DELAY = 10,    /*!< Updates before a waiting launcher slot advances. */
    WEAPON_UPDATE_SWEEP_DURATION = 300, /*!< Updates of the sweeping-beam phase. */
    WEAPON_UPDATE_OPPOSING_PRIMARY_DURATION = 210,   /*!< Updates of the weapon type 26 phase. */
    WEAPON_UPDATE_OPPOSING_SECONDARY_DURATION = 348, /*!< Updates of the weapon type 27 phase. */
    WEAPON_UPDATE_SPIN_DURATION = 600,               /*!< Updates of the spinning phase. */
    WEAPON_UPDATE_CLOAK_DURATION = 600,              /*!< Updates of the cloaking phase. */
    WEAPON_SOUND_SPIN = 22,               /*!< Sound code queued by the spinning phase. */
    WEAPON_SOUND_SWEEP = 24,              /*!< Sound code queued by the sweeping-beam phase. */
    WEAPON_SOUND_OPPOSING_PRIMARY = 28,   /*!< Sound code queued by the weapon type 26 phase. */
    WEAPON_SOUND_OPPOSING_SECONDARY = 29, /*!< Sound code queued by the weapon type 27 phase. */
    WEAPON_SOUND_CLOAK = 30,              /*!< Sound code queued by the cloaking phase. */
    WEAPON_SOUND_SPEED_SIPHON = 31,       /*!< Sound code queued by the speed-siphon phase. */
    WEAPON_UPDATE_ACTIVE_FRAME_STEP = 10, /*!< Weapon HUD counter increase per release update. */
    WEAPON_UPDATE_RISING_RELEASE_TIP_WEIGHT =
        128, /*!< 4096-based weight easing the rising tip angle during release. */
    WEAPON_UPDATE_RISING_RELEASE_SECONDARY_WEIGHT =
        512, /*!< 4096-based weight easing the rising secondary tip angle to 0. */
    WEAPON_UPDATE_RISING_RELEASE_TRANSITION_STEP =
        64, /*!< Transition weight added per rising release update. */
    WEAPON_UPDATE_ROTATING_BEAM_TRANSITION_STEP =
        512, /*!< Transition weight added per rotating-beam release update. */
    WEAPON_UPDATE_LINEAR_INTERPOLATION_MAXIMUM =
        4096, /*!< Transition weight that completes a 4096-based interpolation. */
    WEAPON_UPDATE_INTEGER_RELEASE_WEIGHT =
        512, /*!< 4096-based weight of the integer hinge interpolation during release. */
    WEAPON_UPDATE_OPPOSING_RELEASE_YAW_TARGET =
        -5, /*!< Base hinge target in degrees of the opposing release. */
    WEAPON_UPDATE_AIMED_RELEASE_TIP_TARGET = 66, /*!< Tip hinge target in degrees of the aimed
                                                    release. */
    WEAPON_UPDATE_AIMED_RELEASE_SECONDARY_TARGET =
        132, /*!< Secondary tip hinge target in degrees of the aimed release. */
    WEAPON_UPDATE_DETACHMENT_WEIGHT_STEP = 512, /*!< Transition weight removed per detached
                                                   update. */
    WEAPON_SOUND_DETACHMENT = 13,       /*!< Sound code played when the weapon model detaches. */
    WEAPON_SWEEP_JITTER_RANGE = 10,     /*!< Range of the random jitter of a beam end position. */
    WEAPON_SWEEP_JITTER_OFFSET = 5,     /*!< Offset centring the beam jitter on zero. */
    WEAPON_LAUNCHER_SLOT_QUEUED = 0,    /*!< Launcher slot waiting for the slot two before it. */
    WEAPON_LAUNCHER_SLOT_WAITING = 1,   /*!< Launcher slot counting down the launch delay. */
    WEAPON_LAUNCHER_SLOT_ADVANCING = 2, /*!< Launcher slot turning its hinge to fire. */
    WEAPON_LAUNCHER_SLOT_OPENING = 3,   /*!< Launcher slot opening its cover after firing. */
    WEAPON_LAUNCHER_SLOT_CLOSING = 4,   /*!< Launcher slot closing its cover. */
    WEAPON_LAUNCHER_INITIAL_HINGE_LIMIT = 45, /*!< Hinge limit in degrees of the first pair of
                                                 launcher slots. */
    WEAPON_LAUNCHER_HINGE_LIMIT_STEP = 25     /*!< Hinge limit increase in degrees per slot pair. */
};

/**
 * Advance the weapon controller of a racer by one update.
 *
 * Move the controller to the rear chassis endpoint, count down the weapon HUD highlight, and run
 * the current phase, from deployment of the pending weapon through firing, release, and
 * detachment. Then ease the up vector towards the racer up vector and gravity, and ease the added
 * mount offset towards the target of the weapon type.
 *
 * @param controller Writable weapon controller with an attached racer.
 * @param previous Preceding scene object of the update callback, not read.
 * @ghidraAddress USA: 0x800c6978
 */
void UpdateRacerWeaponController(WeaponUpdateControllerCandidate *controller,
                                 SceneObject *previous);

#endif
