#ifndef XG1_RACER_H
#define XG1_RACER_H

#include "ultratypes.h"

typedef struct {
    u8 unknown[0x4D8]; /* +0x000 */
    s32 nWeaponCode;
    u8 unknownWeaponState[0x14]; /* +0x4DC */
    s32 nPendingWeapon;
    u8 unknownTail[0x27C]; /* +0x4F4 */
} RacerState;

/** @ghidraAddress USA: 0x800c6870 */
void SetRacerPendingWeapon(RacerState *racer, s32 weapon);

/** @ghidraAddress USA: 0x800c6878 */
void SelectRacerWeaponCode61(RacerState *racer);

#endif
