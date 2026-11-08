#include "n64/drafts/projectileformation.h"

#include "common/libultra/include/memory.h"
#include "common/vector.h"

void UpdateTrackGuidedProjectileFormation(TrackGuidedProjectileFormationCandidate *object,
                                          void *previous) {
    f32 up[3], lateral[3];
    f32 factors[PROJECTILE_FORMATION_COUNT] = {0.0f, -0.35f, -0.7f, 0.35f, 0.7f};
    f32 offset;
    RacerWeaponProjectileCandidate *projectile;
    s32 i, count;

    object->position[0] += object->formation.velocity[0];
    object->position[1] += object->formation.velocity[1];
    object->position[2] += object->formation.velocity[2];
    ResolveTrackPathProbeBranches(&object->formation.path, object->position, lateral);
    up[0] = -object->formation.path.sampleUpVectors[object->formation.path.activeSample][0];
    up[1] = -object->formation.path.sampleUpVectors[object->formation.path.activeSample][1];
    up[2] = -object->formation.path.sampleUpVectors[object->formation.path.activeSample][2];
    NormalizeVectorComponentsUnchecked(&up[0], &up[1], &up[2]);
    up[0] *= PROJECTILE_FORMATION_UP_OFFSET;
    up[1] *= PROJECTILE_FORMATION_UP_OFFSET;
    up[2] *= PROJECTILE_FORMATION_UP_OFFSET;
    object->position[0] =
        object->formation.path.samplePositions[object->formation.path.activeSample][0];
    object->position[1] =
        object->formation.path.samplePositions[object->formation.path.activeSample][1];
    object->position[2] =
        object->formation.path.samplePositions[object->formation.path.activeSample][2];
    object->formation.velocity[0] =
        object->formation.path.sampleDirections[object->formation.path.activeSample][0] *
        PROJECTILE_FORMATION_FORWARD_SPEED;
    object->formation.velocity[1] =
        object->formation.path.sampleDirections[object->formation.path.activeSample][1] *
        PROJECTILE_FORMATION_FORWARD_SPEED;
    object->formation.velocity[2] =
        object->formation.path.sampleDirections[object->formation.path.activeSample][2] *
        PROJECTILE_FORMATION_FORWARD_SPEED;
    count = 0;
    for (i = 0; i < PROJECTILE_FORMATION_COUNT; i++) {
        projectile = object->formation.projectiles[i];
        if (projectile) {
            count++;
            offset = factors[i] * object->spread;
            if (factors[i] < 0.0) {
                lateral[0] = object->formation.path
                                 .sampleLateralDirections[object->formation.path.activeSample][0] *
                             object->formation.path.sideWidths[1];
                lateral[1] = object->formation.path
                                 .sampleLateralDirections[object->formation.path.activeSample][1] *
                             object->formation.path.sideWidths[1];
                lateral[2] = object->formation.path
                                 .sampleLateralDirections[object->formation.path.activeSample][2] *
                             object->formation.path.sideWidths[1];
            } else {
                lateral[0] = object->formation.path
                                 .sampleLateralDirections[object->formation.path.activeSample][0] *
                             object->formation.path.sideWidths[0];
                lateral[1] = object->formation.path
                                 .sampleLateralDirections[object->formation.path.activeSample][1] *
                             object->formation.path.sideWidths[0];
                lateral[2] = object->formation.path
                                 .sampleLateralDirections[object->formation.path.activeSample][2] *
                             object->formation.path.sideWidths[0];
            }
            projectile->position.values[0] = object->position[0] + lateral[0] * offset + up[0];
            projectile->position.values[1] = object->position[1] + lateral[1] * offset + up[1];
            projectile->position.values[2] = object->position[2] + lateral[2] * offset + up[2];
            memcpy(projectile->velocity.values,
                   object->formation.velocity,
                   sizeof(projectile->velocity.values));
        }
    }
    if (object->spread < PROJECTILE_FORMATION_MAXIMUM_SPREAD) {
        object->spread += PROJECTILE_FORMATION_SPREAD_STEP;
    }
    if (!count) {
        g_nCombatEffectRemovalRequested = 1;
    }
}
