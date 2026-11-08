#include "n64/drafts/projectilecreate.h"

#include "n64/drafts/projectilerender.h"
#include "n64/drafts/visiblescene.h"
#include "n64/recoveryportal.h"

RacerWeaponProjectileCandidate *
CreateRacerWeaponProjectile(RacerPhysicsStateCandidate *racer,
                            f32 position[3],
                            ProjectileFormationPrefixCandidate *formation,
                            s32 formationIndex,
                            s32 requestSound) {
    RacerWeaponProjectileCandidate *result;
    RacerWeaponProjectileCandidate *object;
    s32 i, point, side;

    result = AllocateCombatEffectSlot(racer->nWeaponCode);
    if (result == 0) {
        return 0;
    }
    result->update = UpdateRacerWeaponProjectile;
    result->render = RenderRacerWeaponProjectile;
    result->flags |= VISIBLE_SCENE_DEFERRED | VISIBLE_SCENE_IGNORE_FACING;
    result->position.values[0] = position[0];
    result->position.values[1] = position[1];
    result->position.values[2] = position[2];
    object = result;
    object->excludedRacerMask = 0;
    for (i = 0; i < g_nCollisionRacerLimit; i++) {
        if (&g_adRacerPhysicsStates[i] == racer) {
            object->excludedRacerMask = 1 << i;
            break;
        }
    }
    object->owner = racer;
    object->trailWriteIndex = 0;
    object->trailPointCount = PROJECTILE_TRAIL_POINT_CAPACITY;
    object->updateTrail = 0;
    object->kind = racer->nWeaponCode;
    object->trailAngle = GenerateBoundedGameRandom(PROJECTILE_INITIAL_ANGLE_RANGE);
    if ((u16)GenerateBoundedGameRandom(PROJECTILE_ANGLE_TURN_CHOICES)) {
        object->trailAngleStep = PROJECTILE_INITIAL_ANGLE_STEP;
    } else {
        object->trailAngleStep = -PROJECTILE_INITIAL_ANGLE_STEP;
    }
    object->trailMaximumRadius = g_flProjectileInitialTrailRadius;
    object->trailRadiusRestart = -(object->trailMaximumRadius * g_dProjectileTrailRestartFraction);
    object->lifetime = PROJECTILE_INITIAL_LIFETIME;
    object->impactDelay = PROJECTILE_INITIAL_IMPACT_DELAY;
    object->trailRadiusStep = g_flProjectileInitialRadiusStep;
    switch (object->kind) {
    case PROJECTILE_TRACK_IMPACT_FIRST:
    case PROJECTILE_TRACK_IMPACT_FIRST + 1:
    case PROJECTILE_TRACK_IMPACT_FIRST + 2:
    case PROJECTILE_TRACK_IMPACT_FIRST + 3:
    case PROJECTILE_TRACK_IMPACT_LAST:
        object->trailMaterial = g_adTrackImpactProjectileTrailMaterial;
        object->model = g_adTrackImpactProjectileModel;
        break;
    case PROJECTILE_HOMING_FIRST:
    case PROJECTILE_HOMING_FIRST + 1:
    case PROJECTILE_HOMING_FIRST + 2:
    case PROJECTILE_HOMING_FIRST + 3:
    case PROJECTILE_HOMING_LAST:
        object->trailMaterial = g_adHomingProjectileTrailMaterial;
        object->model = g_adHomingProjectileModel;
        object->target = 0;
        object->targetSearchTicks = PROJECTILE_TARGET_SEARCH_TICKS;
        break;
    case PROJECTILE_STRAIGHT_FIRST:
    case PROJECTILE_STRAIGHT_LAST:
        object->trailMaximumRadius = g_flStraightProjectileTrailRadius;
        object->trailRadiusRestart =
            -(object->trailMaximumRadius * g_dStraightProjectileRestartFraction);
        object->trailRadiusStep = g_flStraightProjectileRadiusStep;
        object->model = g_adStraightProjectileModel;
        object->updateTrail = 1;
        object->trailMaterial = g_adStraightProjectileTrailMaterial;
        break;
    case PROJECTILE_FORMATION_FIRST:
    case PROJECTILE_FORMATION_FIRST + 1:
    case PROJECTILE_FORMATION_FIRST + 2:
    case PROJECTILE_FORMATION_FIRST + 3:
    case PROJECTILE_FORMATION_LAST:
        object->model = g_adFormationProjectileModel;
        object->trailMaterial = g_adFormationProjectileTrailMaterial;
        object->impactDelay = PROJECTILE_FORMATION_IMPACT_DELAY;
        break;
    }
    object->velocity.values[0] = racer->weaponAimDirection[0] * g_dProjectileInitialSpeed;
    object->velocity.values[1] = racer->weaponAimDirection[1] * g_dProjectileInitialSpeed;
    object->velocity.values[2] = racer->weaponAimDirection[2] * g_dProjectileInitialSpeed;
    object->trailUp = *(ProjectileVector3 *)racer->upVector;
    object->cachedTrailVertices = 0;
    for (point = 0; point < PROJECTILE_TRAIL_POINT_CAPACITY; point++) {
        object->trailPositions[point].values[0] = position[0];
        object->trailPositions[point].values[1] = position[1];
        object->trailPositions[point].values[2] = position[2];
        for (side = 0; side < PROJECTILE_TRAIL_SIDES; side++) {
            object->trailNormals[side][point][0] = 0;
            object->trailNormals[side][point][1] = 0;
            object->trailNormals[side][point][2] = 0;
        }
    }
    object->formation = formation;
    object->formationIndex = formationIndex;
    result->soundHandle = requestSound ? PROJECTILE_SOUND_PENDING : PROJECTILE_SOUND_NONE;
    if (racer && racer->soundRacerIndex < g_nRaceLocalPlayerCount) {
        object->trackingSoundTicks = 0;
    } else {
        object->trackingSoundTicks = PROJECTILE_TRACKING_SOUND_DISABLED;
    }
    object->activePathSample = racer->trackProbe.path.activeSample;
    object->pathNodes[0] = racer->trackProbe.path.nodeIndices[0];
    object->pathNodes[1] = racer->trackProbe.path.nodeIndices[1];
    object->cachedTrailBufferIndex = PROJECTILE_TRAIL_BUFFER_UNCACHED;
    object->lensFlareIndex = AcquireReusableLensFlareAtPosition(result->position.values);
    return result;
}
