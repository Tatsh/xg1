#include "n64/weapon/ballisticupdate.h"

#include "n64/effect/areaexplosion.h"
#include "n64/track/trackcollisiongeometry.h"

void UpdateBallisticRacerProjectile(BallisticProjectilePrefix *object, void *previous) {
    RacerMovementContactCandidate contact;
    f32 explosionDirection[4];
    TrackPathProbeCandidate probe;
    ProjectileVector3 relative;
    ProjectileVector3 currentDirection;
    ProjectileVector3 trackDrift;
    ProjectileVector3 entryDirection;
    ProjectileVector3 side;
    /* The position accesses use a separate base register across the collision probe. */
    BallisticProjectilePrefix *projectile = object;
    s32 i, index, angle;
    f32 sine, cosine;

    entryDirection = object->velocity;
    NormalizeVectorComponentsUnchecked(
        &entryDirection.values[0], &entryDirection.values[1], &entryDirection.values[2]);
    CrossProductWithXAxisFallback(object->velocity.values, object->trailUp.values, side.values);
    NormalizeVectorComponentsUnchecked(&side.values[0], &side.values[1], &side.values[2]);
    switch (object->phase) {
    case BALLISTIC_PROJECTILE_FLYING:
        relative = projectile->position;
        projectile->position.values[0] += object->velocity.values[0];
        projectile->position.values[1] += object->velocity.values[1];
        projectile->position.values[2] += object->velocity.values[2];
        if (object->collisionDelay) {
            object->collisionDelay--;
            contact.kind = TRACK_COLLISION_NO_CONTACT;
        } else {
            RunActiveTrackMovementProbe(
                relative.values, projectile->position.values, BALLISTIC_COLLISION_RADIUS, &contact);
        }
        relative = projectile->position;
        probe.activeSample = object->activePathSample;
        probe.nodeIndices[0] = object->pathNodes[0];
        probe.nodeIndices[1] = object->pathNodes[1];
        ResolveTrackPathProbeBranches(&probe, relative.values, trackDrift.values);
        object->activePathSample = probe.activeSample;
        object->pathNodes[0] = probe.nodeIndices[0];
        object->pathNodes[1] = probe.nodeIndices[1];
        CrossProductWithXAxisFallback(probe.sampleDirections[probe.activeSample],
                                      probe.sampleLateralDirections[probe.activeSample],
                                      trackDrift.values);
        NormalizeVectorComponentsUnchecked(
            &trackDrift.values[0], &trackDrift.values[1], &trackDrift.values[2]);
        trackDrift.values[0] *= BALLISTIC_TRACK_DRIFT;
        trackDrift.values[1] *= BALLISTIC_TRACK_DRIFT;
        trackDrift.values[2] *= BALLISTIC_TRACK_DRIFT;
        object->velocity.values[0] += trackDrift.values[0] * 2;
        object->velocity.values[1] += trackDrift.values[1] * 2;
        object->velocity.values[2] += trackDrift.values[2] * 2;
        if (contact.kind != TRACK_COLLISION_NO_CONTACT) {
            explosionDirection[1] = trackDrift.values[0];
            explosionDirection[2] = trackDrift.values[1];
            explosionDirection[3] = trackDrift.values[2];
            CreateAreaExplosionWithDebris(projectile->position.values,
                                          explosionDirection,
                                          BALLISTIC_EXPLOSION_EXCLUDED_MASK,
                                          AREA_EXPLOSION_TRIPLE_SHELL_FIRST);
            object->lifetime = 0;
        }
        if (object->lifetime) {
            object->lifetime--;
        } else {
            object->phase = BALLISTIC_PROJECTILE_TERMINAL;
        }
        currentDirection = object->velocity;
        guNormalize(
            &currentDirection.values[0], &currentDirection.values[1], &currentDirection.values[2]);
        CrossProductWithXAxisFallback(
            currentDirection.values, object->trailUp.values, relative.values);
        CrossProductWithXAxisFallback(
            relative.values, currentDirection.values, object->trailUp.values);
        SetReusableLensFlarePosition(projectile->position.values, object->lensFlareIndex);
        break;
    case BALLISTIC_PROJECTILE_TERMINAL:
        g_nCombatEffectRemovalRequested = 1;
        ReleaseReusableLensFlare(object->lensFlareIndex);
        break;
    }
    object->trailWriteIndex++;
    if (object->trailWriteIndex >= object->trailPointCount) {
        object->trailWriteIndex = 0;
    }
    index = object->trailWriteIndex;
    object->trailPositions[index].values[0] = 0;
    object->trailPositions[index].values[1] = 0;
    object->trailPositions[index].values[2] = 0;
    entryDirection.values[0] *= BALLISTIC_TRAIL_ADVANCE;
    entryDirection.values[1] *= BALLISTIC_TRAIL_ADVANCE;
    entryDirection.values[2] *= BALLISTIC_TRAIL_ADVANCE;
    angle = object->trailAngle;
    for (i = 0; i < PROJECTILE_TRAIL_SIDES; i++) {
        sine = sins((u16)angle);
        cosine = coss((u16)angle);
        relative.values[0] =
            (side.values[0] * cosine + object->trailUp.values[0] * sine) * PROJECTILE_TRIG_SCALE;
        relative.values[1] =
            (side.values[1] * cosine + object->trailUp.values[1] * sine) * PROJECTILE_TRIG_SCALE;
        relative.values[2] =
            (side.values[2] * cosine + object->trailUp.values[2] * sine) * PROJECTILE_TRIG_SCALE;
        NormalizeVectorComponentsUnchecked(
            &relative.values[0], &relative.values[1], &relative.values[2]);
        object->trailNormals[i][index][0] = relative.values[0] * PROJECTILE_NORMAL_SCALE;
        object->trailNormals[i][index][1] = relative.values[1] * PROJECTILE_NORMAL_SCALE;
        object->trailNormals[i][index][2] = relative.values[2] * PROJECTILE_NORMAL_SCALE;
        angle += PROJECTILE_ANGLE_THIRD_TURN;
        angle = (u16)angle;
    }
    object->trailAngle += object->trailAngleStep;
    if (GenerateBoundedGameRandom(BALLISTIC_TRAIL_TURN_CHOICES) & 1) {
        object->trailAngleStep = -object->trailAngleStep;
    }
    /* The original wraps the angle again after the random turn check. */
    object->trailAngle = (u16)object->trailAngle;
    for (i = 0; i < PROJECTILE_TRAIL_POINT_CAPACITY; i++) {
        if (i != index) {
            object->trailPositions[i].values[0] -= entryDirection.values[0];
            object->trailPositions[i].values[1] -= entryDirection.values[1];
            object->trailPositions[i].values[2] -= entryDirection.values[2];
        }
    }
}
