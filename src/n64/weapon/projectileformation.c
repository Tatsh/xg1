#include "n64/weapon/projectileformation.h"

#include "common/libultra/include/memory.h"
#include "common/vector.h"

void UpdateTrackGuidedProjectileFormation(TrackGuidedProjectileFormationCandidate *object,
                                          void *previous) {
    f32 up[3], lateral[3];
    f32 factors[PROJECTILE_FORMATION_COUNT] = {0.0f, -0.35f, -0.7f, 0.35f, 0.7f};
    f32 offset;
    s32 i, count;
    ProjectileFormationPrefixCandidate *formation = &object->formation;

    object->position[0] += formation->velocity[0];
    object->position[1] += formation->velocity[1];
    object->position[2] += formation->velocity[2];
    ResolveTrackPathProbeBranches(&formation->path, object->position, lateral);
    up[0] = -formation->path.sampleUpVectors[formation->path.activeSample][0];
    up[1] = -formation->path.sampleUpVectors[formation->path.activeSample][1];
    up[2] = -formation->path.sampleUpVectors[formation->path.activeSample][2];
    NormalizeVectorComponentsUnchecked(&up[0], &up[1], &up[2]);
    up[0] *= PROJECTILE_FORMATION_UP_OFFSET;
    up[1] *= PROJECTILE_FORMATION_UP_OFFSET;
    up[2] *= PROJECTILE_FORMATION_UP_OFFSET;
    object->position[0] = formation->path.samplePositions[formation->path.activeSample][0];
    object->position[1] = formation->path.samplePositions[formation->path.activeSample][1];
    object->position[2] = formation->path.samplePositions[formation->path.activeSample][2];
    formation->velocity[0] = formation->path.sampleDirections[formation->path.activeSample][0] *
                             PROJECTILE_FORMATION_FORWARD_SPEED;
    formation->velocity[1] = formation->path.sampleDirections[formation->path.activeSample][1] *
                             PROJECTILE_FORMATION_FORWARD_SPEED;
    formation->velocity[2] = formation->path.sampleDirections[formation->path.activeSample][2] *
                             PROJECTILE_FORMATION_FORWARD_SPEED;
    count = 0;
    for (i = 0; i < PROJECTILE_FORMATION_COUNT; i++) {
        if (formation->projectiles[i]) {
            RacerWeaponProjectileCandidate *member = formation->projectiles[i];
            RacerWeaponProjectileCandidate *projectile = member;
            TrackGuidedProjectileFormationCandidate *center;
            TrackPathProbeCandidate *path = &object->formation.path;

            count++;
            offset = factors[i] * object->spread;
            if (factors[i] < 0.0) {
                lateral[0] =
                    path->sampleLateralDirections[path->activeSample][0] * path->sideWidths[1];
                lateral[1] =
                    path->sampleLateralDirections[path->activeSample][1] * path->sideWidths[1];
                lateral[2] =
                    path->sampleLateralDirections[path->activeSample][2] * path->sideWidths[1];
            } else {
                lateral[0] =
                    path->sampleLateralDirections[path->activeSample][0] * path->sideWidths[0];
                lateral[1] =
                    path->sampleLateralDirections[path->activeSample][1] * path->sideWidths[0];
                lateral[2] =
                    path->sampleLateralDirections[path->activeSample][2] * path->sideWidths[0];
            }
            center = (TrackGuidedProjectileFormationCandidate *)formation;
            projectile->position.values[0] = center->position[0] + lateral[0] * offset + up[0];
            projectile->position.values[1] = center->position[1] + lateral[1] * offset + up[1];
            projectile->position.values[2] = center->position[2] + lateral[2] * offset + up[2];
            memcpy(member->velocity.values,
                   object->formation.velocity,
                   sizeof(member->velocity.values));
        }
    }
    if (object->spread < PROJECTILE_FORMATION_MAXIMUM_SPREAD) {
        object->spread += PROJECTILE_FORMATION_SPREAD_STEP;
    }
    if (!count) {
        g_nCombatEffectRemovalRequested = 1;
    }
}
