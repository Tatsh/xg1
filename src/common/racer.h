#ifndef XG1_RACER_H
#define XG1_RACER_H

#include "lighting.h"
#include "ultratypes.h"

enum { RACER_WEAPON_MOUNT_COUNT = 5 };

struct RacerWeaponControllerCandidate;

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
    u8 unknownSimulationStateAfterLateral[0x60]; /* +0x2e8 */
    PairedLightingState lighting;                /* +0x348 */
    u8 unknownLightingTail[4];                   /* +0x448 */
    f32 gravityAcceleration[3];
    u8 unrecoveredStateBeforeScore[0x2c]; /* +0x458 */
    s32 score;                            /* +0x484 */
    u8 unrecoveredStateAfterScore[0x3c];  /* +0x488 */
    f32 health;                           /* +0x4c4 */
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
    u8 unknownRaceState[0xbc];                               /* +0x538 */
    s32 racePosition;                                        /* +0x5f4 */
    s32 lapProgressOrderIndex;                               /* +0x5f8 */
    u8 unknownRaceStateTail[0xb0];                           /* +0x5fc */
    f32 screenFlashIntensity;
    f32 screenFlashDelayFrames;
    u8 screenFlashColor[4];
    u8 unknownEffectState[4]; /* +0x6B8 */
    s32 transparency;
    u8 unknownTail[0x28];       /* +0x6c0 */
    f32 modelHeightOffset[3];   /* +0x6e8 */
    u8 unknownTravelTail[0x6c]; /* +0x6f4 */
    s32 weaponActiveFrames;     /* +0x760 */
    s32 weaponActivityFrames;   /* +0x764 */
    u8 unknownRacerTail[8];     /* +0x768 */
} RacerState;

/** @ghidraAddress USA: 0x8010d988 */
extern u8 g_abRacerScreenFlashColors[4][4];

/** @ghidraAddress USA: 0x800f4820 */
void SetRacerScreenFlash(RacerState *racer, f32 intensity, f32 delayFrames, s32 colorIndex);

/** @ghidraAddress USA: 0x800c6870 */
void SetRacerPendingWeapon(RacerState *racer, s32 weapon);

/** @ghidraAddress USA: 0x800c6878 */
void SelectRacerWeaponCode61(RacerState *racer);

/** @ghidraAddress USA: 0x800b4b60 */
void UpdateActiveCombatEffects(void);

/** @ghidraAddress USA: 0x800c2618 */
void UpdatePooledRacerShots(void);

#endif
