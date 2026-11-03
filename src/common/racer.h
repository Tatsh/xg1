#ifndef XG1_RACER_H
#define XG1_RACER_H

#include "ultratypes.h"

typedef struct {
    u8 unknown[0x4F0]; /* +0x000 */
    s32 nPendingWeapon;
    u8 unknownTail[0x27C]; /* +0x4F4 */
} RacerState;

/** @ghidraAddress USA: 0x800c6870 */
void SetRacerPendingWeapon(RacerState *racer, s32 weapon);

#endif
