#ifndef XG1_RACER_H
#define XG1_RACER_H

#include "ultratypes.h"

enum { RACER_WEAPON_MOUNT_COUNT = 5 };

typedef struct {
    u8 unknown[0x1F0]; /* +0x000 */
    u32 *pModelRoot;
    u8 unknownSimulationState[0x2D4]; /* +0x1F4 */
    s32 primaryWeaponType;
    f32 weaponEnergy;
    f32 primaryWeaponCooldown;
    s32 primaryWeaponBarrelSide;
    s32 nWeaponCode;
    u8 unknownWeaponState[0x14]; /* +0x4DC */
    s32 nPendingWeapon;
    s32 weaponFireEvent;
    f32 weaponMountPositions[RACER_WEAPON_MOUNT_COUNT][3];
    u8 unknownRaceState[0x178]; /* +0x534 */
    f32 screenFlashIntensity;
    f32 screenFlashDelayFrames;
    u8 screenFlashColor[4];
    u8 unknownTail[0xB8]; /* +0x6B8 */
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
