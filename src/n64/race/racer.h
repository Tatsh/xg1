#ifndef XG1_RACER_H
#define XG1_RACER_H

/**
 * @file
 * Racer record as seen by the weapon, effect, and model routines, with its control modes, screen
 * flash, pending weapon, and pooled beam updates.
 */

#include "common/vector.h"
#include "n64/graphics/lighting.h"
#include "n64/pickup/trackpickup.h"
#include "n64/scene/scenebillboard.h"
#include "ultratypes.h"

/** Number of weapon mount positions in a racer. */
enum {
    RACER_WEAPON_MOUNT_COUNT = 5 /*!< Entries of RacerState::weaponMountPositions. */
};

/** Weapon code of a racer without a pickup weapon. */
enum {
    RACER_WEAPON_UNEQUIPPED = 61 /*!< Written at reset and after the final shot of a weapon. */
};

/** Values of RacerState::controlMode. */
enum {
    RACER_CONTROL_HUMAN = 0,        /*!< A local player steers the racer. */
    RACER_CONTROL_AI = 1,           /*!< AI inputs steer the racer, also in attract mode. */
    RACER_CONTROL_TRACK_MOTION = 2, /*!< IntegrateRacerTrackConstrainedMotion moves the racer. */
    RACER_CONTROL_ELIMINATED = 4    /*!< Eliminated, raised out of view, and not integrated. */
};

/** Weapon controller of a racer. */
struct RacerWeaponControllerCandidate;
/** Chase formation that a track-motion racer belongs to. */
struct SixRacerChaseFormationState;
/** Handling and weapon parameters of a vehicle. */
typedef struct RacerPhysicsVehicleParametersCandidate RacerPhysicsVehicleParametersCandidate;

/** Sentinel for a contact that has not intersected any surface. */
enum {
    RACER_CONTACT_NONE = -1 /*!< No track surface was hit. */
};

/** Track contact corrections and classification for one movement probe. */
typedef struct {
    f32 velocityCorrection[3]; /*!< XYZ correction to the racer's movement. */
    f32 surfaceCorrection[3];  /*!< XYZ correction from the contacted surface. */
    s32 kind;                  /*!< Contact kind, or RACER_CONTACT_NONE. */
    u32 contactKindMask;       /*!< Bit mask of surface kinds encountered. */
} RacerMovementContactCandidate;

/** Reset a movement contact to zero corrections and no detected surface.
 *
 * @param contact Writable 32-byte movement-contact record.
 * @pre contact points to a complete writable record.
 * @ghidraAddress USA: 0x8004ee30
 */
void ResetCollisionContact(RacerMovementContactCandidate *contact);

/**
 * Racer record of 0x770 bytes, an older view of RacerPhysicsStateCandidate. The weapon, effect,
 * and model routines cast racer physics records to this type.
 */
typedef struct {
    f32 position[3];       /*!< World position of the racer, at 0x0. */
    u8 unknown[0x24];      /*!< Bytes at 0xc..0x2f; meaning unrecovered. */
    Mtx cameraOrientation; /*!< Orientation that the follow camera builds from its look direction
                              and up vector, at 0x30. */
    u8 unrecoveredRenderState[0x180]; /*!< Bytes at 0x70..0x1ef; meaning unrecovered. */
    u32 *pModelRoot; /*!< Relocated vehicle model root, or null for an unused racer slot, at 0x1f0.
                      */
    u8 unknownSimulationState[0x7C]; /*!< Unrecovered bytes at 0x1f4..0x26f, where
                                        RacerPhysicsStateCandidate places model state and the
                                        current and previous velocities. */
    f32 chassisEndpoints[2][3]; /*!< Two chassis endpoints in world space, at 0x270. Endpoint zero
                                   starts beams and drives path tracking. */
    u8 unknownSimulationStateTail[0x30];    /*!< Unrecovered bytes at 0x288..0x2b7, where
                                               RacerPhysicsStateCandidate places secondary chassis
                                               points and their velocities. */
    f32 upVector[3];                        /*!< Up axis of the racer, at 0x2b8. */
    u8 unknownSimulationStateAfterUp[0x18]; /*!< Unrecovered bytes at 0x2c4..0x2db, where
                                               RacerPhysicsStateCandidate places the up-vector
                                               offset and the forward direction. */
    f32 lateralDirection[3];                /*!< Lateral axis of the racer, at 0x2dc. */
    u8 unknownSimulationStateAfterLateral
        [0x18]; /*!< Unrecovered bytes at 0x2e8..0x2ff, where RacerPhysicsStateCandidate places
                   steering bytes, the collision extent, size floats, and the forward speed. */
    RacerPhysicsVehicleParametersCandidate
        *vehicleParameters; /*!< Handling and weapon parameters of the vehicle, at 0x300. */
    u8 unrecoveredVehicleContactState[0x44]; /*!< Unrecovered bytes at 0x304..0x347, where
                                                RacerPhysicsStateCandidate places the rear and front
                                                track contacts and a reset-only word. */
    PairedLightingState lighting;   /*!< Lighting sampled from the track at the racer, at 0x348. */
    GravityVectorCandidate gravity; /*!< Gravity applied to the racer, at 0x448. */
    u8 unrecoveredStateBeforeScore[0x2c]; /*!< Unrecovered bytes at 0x458..0x483, where
                                             RacerPhysicsStateCandidate places gravity bytes, the
                                             camera mode, and lap timing. */
    s32 score;                            /*!< Current racer score, cleared at reset, at 0x484. */
    u32 raceEventFlags;    /*!< Race event bits tested by the results screen, cleared at reset, at
                              0x488. */
    s32 lastScoreDropTick; /*!< Tick of the last successful dropped-score allocation, at 0x48c. */
    s32 overtakeCount;     /*!< Race positions gained during the race, at 0x490. The results screen
                              compares the count of the first racer with 25. */
    u8 unrecoveredStateAfterOvertakes
        [0x1c]; /*!< Unrecovered bytes at 0x494..0x4af, where RacerPhysicsStateCandidate places
                   boost strength, boost charges and timers, and input effect frames. */
    s32 impactPending;      /*!< Non-zero after impact damage until the impact effect consumes
                               impactDirection, at 0x4b0. */
    f32 impactDirection[3]; /*!< Direction of the latest damaging impact, copied to the impact
                               effect, at 0x4b4. */
    s32 activeFieldMode;    /*!< Active field from the RACER_FIELD constants, at 0x4c0. */
    f32 health;             /*!< Remaining health, full at reset and reduced by damage, at 0x4c4. */
    s32 primaryWeaponType;  /*!< Primary weapon code copied from the vehicle parameters at reset, at
                               0x4c8. */
    f32 weaponEnergy; /*!< Primary weapon energy, consumed per shot and displayed by the energy
                         gauge, at 0x4cc. */
    f32 primaryWeaponCooldown;   /*!< Time until the next primary shot, counted down each update, at
                                    0x4d0. */
    s32 primaryWeaponBarrelSide; /*!< Primary barrel of the next shot, toggled between zero and one,
                                    at 0x4d4. */
    s32 nWeaponCode; /*!< Code of the equipped pickup weapon, or RACER_WEAPON_UNEQUIPPED, at 0x4d8.
                      */
    s32 remainingWeaponShots;  /*!< Shots remaining for the equipped pickup weapon, at 0x4dc. */
    u8 unknownWeaponState[4];  /*!< Word at 0x4e0; meaning unrecovered. */
    f32 weaponAimDirection[3]; /*!< Aim direction of weapons and beams, reset along positive Z, at
                                  0x4e4. */
    s32 nPendingWeapon; /*!< Weapon code of a collected pickup awaiting the weapon update, or -1, at
                           0x4f0. */
    s32 weaponFireEvent; /*!< Number of the latest shot, RACER_WEAPON_FINAL_SHOT_EVENT, or zero when
                            idle, at 0x4f4. */
    f32 weaponMountPositions[RACER_WEAPON_MOUNT_COUNT]
                            [3]; /*!< World positions of the weapon mounts, at 0x4f8. */
    struct RacerWeaponControllerCandidate
        *weaponController; /*!< Weapon controller created at the first reset, at 0x534. */
    u8 unknownRaceStateBeforeLateralDirections
        [0x70]; /*!< Unrecovered bytes at 0x538..0x5a7, where RacerPhysicsStateCandidate places the
                   particle emitter, the frame displacement, and the start of the track probe. */
    f32 trackLateralDirections[2][3]; /*!< Lateral axes of the two path branch samples, at 0x5a8. */
    f32 trackSideWidths[2]; /*!< Corridor widths on the positive and negative sides of the path, at
                               0x5c0. */
    u8 unknownRaceStateAfterSideWidths[0x2c]; /*!< Unrecovered bytes at 0x5c8..0x5f3, where
                                                 RacerPhysicsStateCandidate places path sample
                                                 directions, progress, transition node, branch
                                                 attributes, and two reset-only words. */
    s32 racePosition;                         /*!< Current race position, from 1, at 0x5f4. */
    s32 lapProgressOrderIndex; /*!< Index of the racer in g_anLapProgressRacerOrder, at 0x5f8. */
    s32 aiPassSide; /*!< Direction, -1 or 1, in which the AI passes the racer ahead, or zero when
                       not passing, at 0x5fc. */
    u8 unrecoveredTrackProbeTail[4]; /*!< Word at 0x600 at the end of the track probe; meaning
                                        unrecovered. */
    s32 finishState;    /*!< Non-zero once the racer has finished or been eliminated, at 0x604. */
    s32 finishPosition; /*!< Finishing order, from 1, at 0x608. */
    s32 finishLapTicks; /*!< Final lap duration in ticks, the elimination tick, or -1, at 0x60c. */
    s32 cachedHudSpeed; /*!< Speed that the HUD records each frame and displays after the finish, at
                           0x610. */
    s32 cachedHudHealth; /*!< Health that the HUD records each frame and displays after the finish,
                            at 0x614. */
    RacerMovementContactCandidate
        cachedFrontTrackContact; /*!< Last front contact with a correction, reused while
                                    frontContactFrames counts down, at 0x618. */
    RacerMovementContactCandidate
        cachedRearTrackContact;   /*!< Last rear contact with a correction, reused while
                                     rearContactFrames counts down, at 0x638. */
    s32 frontContactFrames;       /*!< Updates for which the cached front contact persists, from
                                     RACER_CONTACT_PERSISTENCE_FRAMES, at 0x658. */
    s32 rearContactFrames;        /*!< Updates for which the cached rear contact persists, from
                                     RACER_CONTACT_PERSISTENCE_FRAMES, at 0x65c. */
    s32 storedPortalProgress;     /*!< Path progress recorded for a portal return,
                                     PORTAL_RETURN_DISABLED, or PORTAL_RETURN_EXPIRED, at 0x660. */
    s32 requestedWeaponSoundCode; /*!< Requested weapon sound code, or -1, at 0x664. */
    s32 sustainedWeaponSoundCode; /*!< Queued sustained sound code, or -1, at 0x668. */
    s32 lastRateLimitedSoundTick; /*!< Tick of the last rate-limited racer sound, at 0x66c. */
    s32 nearbyPickupCount; /*!< Number of nearby pickups recorded this update, up to four, at 0x670.
                            */
    f32 nearbyPickupDistances[4];           /*!< Distances to the nearby pickups, at 0x674. */
    TrackPickupCandidate *nearbyPickups[4]; /*!< Nearest track pickups, at 0x684. */
    u8 unknownRaceStateAfterPickups[0x18];  /*!< Unrecovered bytes at 0x694..0x6ab, where
                                               RacerPhysicsStateCandidate places the last front and
                                               rear probe positions. */
    f32 screenFlashIntensity; /*!< Screen flash intensity, faded by 0.01 per update after the delay,
                                 at 0x6ac. */
    f32 screenFlashDelayFrames; /*!< Updates before the screen flash starts to fade, at 0x6b0. */
    u8 screenFlashColor[4];     /*!< RGBA colour of the screen flash, at 0x6b4. */
    u8 unknownEffectState[4];   /*!< Unrecovered bytes at 0x6b8, where RacerPhysicsStateCandidate
                                   places the steering disruption. */
    s32 transparency;           /*!< Cloak transparency from zero, opaque, to 255, at 0x6bc. */
    s32 aiWeaponCooldownFrames; /*!< Updates before the AI considers the pickup weapon again, set to
                                   120 after a shot, at 0x6c0. */
    u8 unknownTail[0x24]; /*!< Unrecovered bytes at 0x6c4..0x6e7, where RacerPhysicsStateCandidate
                             places the sound racer index, the camera, contact and recovery flags,
                             and the travel phase. */
    f32 modelHeightOffset[3]; /*!< Offset scaled by the rear render height of the model, at 0x6e8.
                               */
    s32 aiWeaponDelayFrames;  /*!< Updates before the AI may fire, set from the neighbour response,
                                 at 0x6f4. */
    s32 controlMode; /*!< Controller of the racer from the RACER_CONTROL constants, at 0x6f8. */
    u8 unknownTravelTail[8]; /*!< Bytes at 0x6fc..0x703 whose first word track-motion setup clears;
                                meaning unrecovered. */
    f32 damageScale; /*!< Incoming damage multiplier at 0x704, applied before health subtraction. */
    f32 primaryWeaponEnergyScale; /*!< Vehicle multiplier of primary weapon energy costs, at 0x708.
                                   */
    f32 chaseLongitudinalCorrection; /*!< Correction along the path applied by track motion to a
                                        chase formation member, at 0x70c. */
    f32 chaseLateralCorrection; /*!< Correction across the path applied by track motion to a chase
                                   formation member, at 0x710. */
    s16 effectsInitialized;     /*!< Non-zero once reset has created the racer effects and weapon
                                   controller, at 0x714. */
    u8 unrecoveredTravelControlTail[2]; /*!< Bytes at 0x716..0x717; meaning unrecovered. */
    s32 recoveryState; /*!< Recovery progress, RACER_RECOVERY_IDLE, RACER_RECOVERY_ACTIVE, or
                          PORTAL_RECOVERY_COMPLETE, at 0x718. */
    struct SixRacerChaseFormationState
        *chaseFormation;  /*!< Chase formation of a member racer, at 0x71c. */
    s32 chaseMemberIndex; /*!< Member slot in the chase formation, from 0 to 5, at 0x720. */
    CameraFacingSceneBillboard
        *raceMarkerBillboard; /*!< Billboard that follows the racer, or null, at 0x724. */
    u8 unknownTravelAfterBillboard[0x2c]; /*!< Unrecovered bytes at 0x728..0x753, where
                                             RacerPhysicsStateCandidate places notification counters
                                             and the finish drift motion. */
    s32 lastProjectileLaunchTick; /*!< Tick of the last projectile launch, or -1, at 0x754. */
    s32 lastHitTick;              /*!< Tick of the last damaging hit, or -1, at 0x758. */
    s32 impactFlashFrames; /*!< Frames of the health gauge flash after an impact, from 60, at 0x75c.
                            */
    s32 weaponActiveFrames;   /*!< Accumulated frames of the active weapon, added to the HUD icon
                                 rotation, at 0x760. */
    s32 weaponActivityFrames; /*!< Countdown of the weapon HUD highlight, at 0x764. */
    s32 aiPrimaryFireDecisionFrames; /*!< Updates until the AI reconsiders primary fire, reloaded
                                        with 60 plus a random value below 120, at 0x768. */
    s32 aiPrimaryFireEnabled; /*!< Non-zero while the AI fires the primary weapon, at 0x76c. */
} RacerState;

/**
 * Four RGBA screen flash colours, indexed by the colour argument of SetRacerScreenFlash.
 *
 * @ghidraAddress USA: 0x8010d988
 */
extern u8 g_abRacerScreenFlashColors[4][4];

/**
 * Start a screen flash for a racer.
 *
 * @param racer The racer whose viewport flashes.
 * @param intensity The initial flash intensity.
 * @param delayFrames The updates before the intensity starts to fade.
 * @param colorIndex The row of g_abRacerScreenFlashColors, from 0 to 3.
 * @ghidraAddress USA: 0x800f4820
 */
void SetRacerScreenFlash(RacerState *racer, f32 intensity, f32 delayFrames, s32 colorIndex);

/** Advance each active racer's screen flash by one frame. The initial delay counts down
 * before the flash intensity fades to zero.
 * @pre The active racer count identifies valid entries in g_adRacerPhysicsStates.
 * @ghidraAddress USA: 0x800f49bc
 */
void UpdateRacerScreenFlashDecay(void);

/**
 * Record a weapon code for the weapon update to equip.
 *
 * @param racer The racer that collected the weapon.
 * @param weapon The weapon code, stored in nPendingWeapon.
 * @ghidraAddress USA: 0x800c6870
 */
void SetRacerPendingWeapon(RacerState *racer, s32 weapon);

/**
 * Clear the pickup weapon of a racer by writing RACER_WEAPON_UNEQUIPPED to nWeaponCode.
 *
 * @param racer The racer whose weapon is cleared.
 * @ghidraAddress USA: 0x800c6878
 */
void SelectRacerWeaponCode61(RacerState *racer);

/**
 * Update each active combat effect and recycle slots whose callbacks request removal.
 * The predecessor remains unchanged after removal so the next effect stays linked.
 * @pre Active and free combat-effect lists contain valid pool slots and callbacks.
 * @ghidraAddress USA: 0x800b4b60
 */
void UpdateActiveCombatEffects(void);

/**
 * Update each active beam of the racer beam pool. A beam with a refresh request retargets the
 * racer best aligned with the aim direction of its owner. Each beam damages the racers within its
 * hit radius and dispatches an impact at a racer hit or where it meets track geometry.
 *
 * @ghidraAddress USA: 0x800c2618
 */
void UpdatePooledRacerShots(void);

#endif
