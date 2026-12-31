#include "n64/weapon/spreadvolley.h"

#include "common/libultra/include/gu.h"
#include "common/vector.h"
#include "n64/weapon/projectilecreate.h"

enum {
    SPREAD_VOLLEY_TWO_SHOT_WEAPON = PROJECTILE_STRAIGHT_FIRST,
    SPREAD_VOLLEY_TWO_SHOT_LIMIT = 3,
    SPREAD_VOLLEY_TWO_SHOT_STRIDE = 2,
    SPREAD_VOLLEY_FOUR_SHOT_LIMIT = 4,
    SPREAD_VOLLEY_FOUR_SHOT_STRIDE = 1,
    SPREAD_VOLLEY_INNER_NEGATIVE_ANGLE = 0xfeef,
    SPREAD_VOLLEY_OUTER_NEGATIVE_ANGLE = 0xfccd,
    SPREAD_VOLLEY_INNER_POSITIVE_ANGLE = 0x0111,
    SPREAD_VOLLEY_OUTER_POSITIVE_ANGLE = 0x0333
};

#define SPREAD_VOLLEY_TRIG_SCALE (1.0 / 32768.0)

void FireRacerSpreadVolley(RacerPhysicsStateCandidate *racer) {
    ProjectileVector3 direction;
    s32 angles[SPREAD_VOLLEY_FOUR_SHOT_LIMIT] = {SPREAD_VOLLEY_INNER_NEGATIVE_ANGLE,
                                                 SPREAD_VOLLEY_OUTER_NEGATIVE_ANGLE,
                                                 SPREAD_VOLLEY_INNER_POSITIVE_ANGLE,
                                                 SPREAD_VOLLEY_OUTER_POSITIVE_ANGLE};
    u32 first;
    s32 index;
    s32 limit;
    s32 stride;
    f32 sine;
    f32 cosine;

    direction = *(ProjectileVector3 *)racer->weaponAimDirection;
    if (racer->nWeaponCode == SPREAD_VOLLEY_TWO_SHOT_WEAPON) {
        first = 0;
        limit = SPREAD_VOLLEY_TWO_SHOT_LIMIT;
        stride = SPREAD_VOLLEY_TWO_SHOT_STRIDE;
    } else {
        first = 0;
        limit = SPREAD_VOLLEY_FOUR_SHOT_LIMIT;
        stride = SPREAD_VOLLEY_FOUR_SHOT_STRIDE;
    }
    for (index = first; index < limit; index += stride) {
        sine = sins(angles[index]);
        cosine = coss(angles[index]);
        racer->weaponAimDirection[0] =
            (direction.values[0] * cosine + racer->lateralDirection[0] * sine) *
            SPREAD_VOLLEY_TRIG_SCALE;
        racer->weaponAimDirection[1] =
            (direction.values[1] * cosine + racer->lateralDirection[1] * sine) *
            SPREAD_VOLLEY_TRIG_SCALE;
        racer->weaponAimDirection[2] =
            (direction.values[2] * cosine + racer->lateralDirection[2] * sine) *
            SPREAD_VOLLEY_TRIG_SCALE;
        NormalizeVectorComponentsUnchecked(&racer->weaponAimDirection[0],
                                           &racer->weaponAimDirection[1],
                                           &racer->weaponAimDirection[2]);
        CreateRacerWeaponProjectile(
            racer, racer->weaponMountPositions[index + 1], 0, 0, !(index & 1));
    }
    *(ProjectileVector3 *)racer->weaponAimDirection = direction;
}
