#include "n64/race/racer.h"

void SetRacerPendingWeapon(RacerState *racer, s32 weapon) {
    racer->nPendingWeapon = weapon;
}

void SelectRacerWeaponCode61(RacerState *racer) {
    racer->nWeaponCode = RACER_WEAPON_UNEQUIPPED;
}
