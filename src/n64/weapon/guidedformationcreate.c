#include "n64/weapon/guidedformationcreate.h"

#include "common/libultra/include/memory.h"
#include "n64/scene/scenehooks.h"

void CreateTrackGuidedProjectileFormation(RacerPhysicsStateCandidate *racer) {
    f32 aim[3];
    s32 angles[PROJECTILE_FORMATION_COUNT] = {GUIDED_FORMATION_CENTER_ANGLE,
                                              GUIDED_FORMATION_INNER_LEFT_ANGLE,
                                              GUIDED_FORMATION_OUTER_LEFT_ANGLE,
                                              GUIDED_FORMATION_INNER_RIGHT_ANGLE,
                                              GUIDED_FORMATION_OUTER_RIGHT_ANGLE};
    f32 sine, cosine;
    TrackGuidedProjectileFormationCandidate *slot;
    TrackGuidedProjectileFormationCandidate *controller;
    s32 first, limit, step, index, next, requestSound;

    slot = AllocateCombatEffectSlot(racer->nWeaponCode);
    if (slot) {
        slot->update = UpdateTrackGuidedProjectileFormation;
        slot->flags = 0;
        slot->render = SkipWeaponFormationControllerRendering;
        memcpy(slot->position, racer->chassisEndpoints[1], sizeof(slot->position));
        controller = slot;
        controller->formation.path = racer->trackProbe.path;
        memcpy(controller->formation.velocity,
               racer->weaponAimDirection,
               sizeof(controller->formation.velocity));
        controller->spread = GUIDED_FORMATION_INITIAL_SPREAD;
        memcpy(aim, racer->weaponAimDirection, sizeof(aim));
        switch (racer->nWeaponCode) {
        case GUIDED_FORMATION_SINGLE:
            first = 0;
            limit = 1;
            step = 1;
            break;
        case GUIDED_FORMATION_PAIR:
            first = 1;
            limit = 4;
            step = 2;
            break;
        case GUIDED_FORMATION_WIDE_TRIPLE:
            first = 0;
            limit = 5;
            step = 2;
            break;
        case GUIDED_FORMATION_FOUR:
            first = 1;
            limit = 5;
            step = 1;
            break;
        case GUIDED_FORMATION_FIVE:
        default:
            first = 0;
            limit = 5;
            step = 1;
            break;
        }
        for (index = PROJECTILE_FORMATION_COUNT - 1; index >= 0; index--) {
            controller->formation.projectiles[index] = 0;
        }
        requestSound = 1;
        for (index = first; index < limit; index = next) {
            next = index + step;
            if (next >= limit) {
                requestSound = 1;
            }
            sine = sins((u16)angles[index]);
            cosine = coss((u16)angles[index]);
            racer->weaponAimDirection[0] =
                (aim[0] * cosine + racer->lateralDirection[0] * sine) * PROJECTILE_TRIG_SCALE;
            racer->weaponAimDirection[1] =
                (aim[1] * cosine + racer->lateralDirection[1] * sine) * PROJECTILE_TRIG_SCALE;
            racer->weaponAimDirection[2] =
                (aim[2] * cosine + racer->lateralDirection[2] * sine) * PROJECTILE_TRIG_SCALE;
            NormalizeVectorComponentsUnchecked(&racer->weaponAimDirection[0],
                                               &racer->weaponAimDirection[1],
                                               &racer->weaponAimDirection[2]);
            controller->formation.projectiles[index] =
                CreateRacerWeaponProjectile(racer,
                                            racer->weaponMountPositions[index],
                                            &controller->formation,
                                            index,
                                            requestSound);
            requestSound = 0;
        }
        memcpy(racer->weaponAimDirection, aim, sizeof(aim));
    }
}
