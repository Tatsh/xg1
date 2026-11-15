#ifndef XG1_RACER_H
#define XG1_RACER_H

#include "lighting.h"
#include "scenebillboard.h"
#include "trackpickup.h"
#include "ultratypes.h"
#include "vector.h"

enum { RACER_WEAPON_MOUNT_COUNT = 5 };
enum { RACER_WEAPON_UNEQUIPPED = 61 };

enum {
    RACER_CONTROL_HUMAN = 0,
    RACER_CONTROL_AI = 1,
    RACER_CONTROL_TRACK_MOTION = 2,
    RACER_CONTROL_ELIMINATED = 4
};

struct RacerWeaponControllerCandidate;
struct SixRacerChaseFormationState;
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
 * @param contact Writable 32-byte movement-contact record.
 * @pre contact points to a complete writable record.
 * @ghidraAddress USA: 0x8004ee30
 */
void ResetCollisionContact(RacerMovementContactCandidate *contact);

typedef struct {
    f32 position[3];
    u8 unknown[0x24];                 /* +0xc */
    Mtx cameraOrientation;            /* +0x30 */
    u8 unrecoveredRenderState[0x180]; /* +0x70 */
    u32 *pModelRoot;
    u8 unknownSimulationState[0x7C]; /* +0x1F4 */
    f32 chassisEndpoints[2][3];
    u8 unknownSimulationStateTail[0x30]; /* +0x288 */
    f32 upVector[3];
    u8 unknownSimulationStateAfterUp[0x18]; /* +0x2C4 */
    f32 lateralDirection[3];
    u8 unknownSimulationStateAfterLateral[0x18];               /* +0x2e8 */
    RacerPhysicsVehicleParametersCandidate *vehicleParameters; /* +0x300 */
    u8 unrecoveredVehicleContactState[0x44];                   /* +0x304 */
    PairedLightingState lighting;                              /* +0x348 */
    GravityVectorCandidate gravity;                            /* +0x448 */
    u8 unrecoveredStateBeforeScore[0x2c];                      /* +0x458 */
    s32 score;                                                 /* +0x484 */
    u32 raceEventFlags;                                        /* +0x488 */
    s32 lastScoreDropTick; /*!< Tick of the last successful dropped-score allocation, at 0x48c. */
    s32 overtakeCount;     /* +0x490 */
    u8 unrecoveredStateAfterOvertakes[0x1c]; /* +0x494 */
    s32 impactPending;                       /* +0x4b0 */
    f32 impactDirection[3];                  /* +0x4b4 */
    s32 activeFieldMode;                     /* +0x4c0 */
    f32 health;                              /* +0x4c4 */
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
    u8 unknownRaceStateBeforeLateralDirections[0x70];        /* +0x538 */
    f32 trackLateralDirections[2][3];                        /* +0x5a8 */
    f32 trackSideWidths[2];                                  /* +0x5c0 */
    u8 unknownRaceStateAfterSideWidths[0x2c];                /* +0x5c8 */
    s32 racePosition;                                        /* +0x5f4 */
    s32 lapProgressOrderIndex;                               /* +0x5f8 */
    s32 aiPassSide;                                          /* +0x5fc */
    u8 unrecoveredTrackProbeTail[4];                         /* +0x600 */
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
    u8 unknownRaceStateAfterPickups[0x18];  /* +0x694 */
    f32 screenFlashIntensity;
    f32 screenFlashDelayFrames;
    u8 screenFlashColor[4];
    u8 unknownEffectState[4]; /* +0x6B8 */
    s32 transparency;
    s32 aiWeaponCooldownFrames; /* +0x6c0 */
    u8 unknownTail[0x24];       /* +0x6c4 */
    f32 modelHeightOffset[3];   /* +0x6e8 */
    s32 aiWeaponDelayFrames;    /* +0x6f4 */
    s32 controlMode;            /* +0x6f8 */
    u8 unknownTravelTail[8];    /* +0x6fc */
    f32 damageScale; /*!< Incoming damage multiplier at 0x704, applied before health subtraction. */
    f32 primaryWeaponEnergyScale;                       /* +0x708 */
    f32 chaseLongitudinalCorrection;                    /* +0x70c, chase control mode */
    f32 chaseLateralCorrection;                         /* +0x710, chase control mode */
    s16 effectsInitialized;                             /* +0x714 */
    u8 unrecoveredTravelControlTail[2];                 /* +0x716 */
    s32 recoveryState;                                  /* +0x718 */
    struct SixRacerChaseFormationState *chaseFormation; /* +0x71c */
    s32 chaseMemberIndex;                               /* +0x720 */
    CameraFacingSceneBillboard *raceMarkerBillboard;    /* +0x724 */
    u8 unknownTravelAfterBillboard[0x2c];               /* +0x728 */
    s32 lastProjectileLaunchTick;                       /* +0x754 */
    s32 lastHitTick;                                    /* +0x758 */
    s32 impactFlashFrames;                              /* +0x75c */
    s32 weaponActiveFrames;                             /* +0x760 */
    s32 weaponActivityFrames;                           /* +0x764 */
    s32 aiPrimaryFireDecisionFrames;                    /* +0x768 */
    s32 aiPrimaryFireEnabled;                           /* +0x76c */
} RacerState;

/** @ghidraAddress USA: 0x8010d988 */
extern u8 g_abRacerScreenFlashColors[4][4];

/** One-frame delay decrement for the screen flash.
 * @ghidraAddress USA: 0x8009ea5c
 */
extern const f32 g_flScreenFlashDelayTick;

/** Double-precision intensity decay applied after the screen-flash delay expires.
 * @ghidraAddress USA: 0x8009ea60
 */
extern const f64 g_dScreenFlashIntensityFadeStep;

/** @ghidraAddress USA: 0x800f4820 */
void SetRacerScreenFlash(RacerState *racer, f32 intensity, f32 delayFrames, s32 colorIndex);

/** Advance each active racer's screen flash by one frame. The initial delay counts down
 * before the flash intensity fades to zero.
 * @pre The active racer count identifies valid entries in g_adRacerPhysicsStates.
 * @ghidraAddress USA: 0x800f49bc
 */
void UpdateRacerScreenFlashDecay(void);

/** @ghidraAddress USA: 0x800c6870 */
void SetRacerPendingWeapon(RacerState *racer, s32 weapon);

/** @ghidraAddress USA: 0x800c6878 */
void SelectRacerWeaponCode61(RacerState *racer);

/**
 * Update each active combat effect and recycle slots whose callbacks request removal.
 * The predecessor remains unchanged after removal so the next effect stays linked.
 * @pre Active and free combat-effect lists contain valid pool slots and callbacks.
 * @ghidraAddress USA: 0x800b4b60
 */
void UpdateActiveCombatEffects(void);

/** @ghidraAddress USA: 0x800c2618 */
void UpdatePooledRacerShots(void);

#endif
