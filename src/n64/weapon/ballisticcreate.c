#include "n64/graphics/matrix.h"
#include "n64/scene/lensflare.h"
#include "n64/track/recoveryportal.h"
#include "n64/weapon/ballisticupdate.h"
#include "n64/weapon/weaponupdate.h"

void CreateBallisticRacerProjectile(WeaponUpdateRacerCandidate *racer,
                                    f32 origin[3],
                                    f32 offset[3],
                                    f32 angle) {
    f32 orientation[4][4];
    f32 transform[4][4];
    f32 translated[4][4];
    ProjectileVector3 point;
    ProjectileVector3 rearPoint;
    ProjectileVector3 direction;
    BallisticProjectilePrefix *slot;
    BallisticProjectilePrefix *object;
    volatile f32 *radius;
    s32 pointIndex;
    s32 side;

    slot = AllocateCombatEffectSlot(racer->nWeaponCode);
    if (!slot) {
        return;
    }
    slot->update = UpdateBallisticRacerProjectile;
    slot->render = RenderBallisticRacerProjectile;
    slot->flags |= BALLISTIC_DEFERRED_RENDER;
    object = slot;
    object->position.values[0] = origin[0];
    object->position.values[1] = origin[1];
    object->position.values[2] = origin[2];
    {
        f32 x, y, z;
        x = racer->frameDisplacement[0];
        y = racer->frameDisplacement[1];
        z = racer->frameDisplacement[2];
        direction.values[0] = x;
        direction.values[1] = y;
        direction.values[2] = z;
    }
    direction.values[0] *= direction.values[0];
    direction.values[1] *= direction.values[1];
    direction.values[2] *= direction.values[2];
    direction.values[0] += direction.values[1] + direction.values[2];
    object->inheritedSpeed = __builtin_sqrtf(direction.values[0]);
    if (object->inheritedSpeed > g_dBallisticInheritedSpeedLimit) {
        object->inheritedSpeed = g_flBallisticInheritedSpeedLimit;
    }
    {
        f32 x, y, z;
        x = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
        y = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
        z = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
        direction.values[0] = x;
        direction.values[1] = y;
        direction.values[2] = z;
    }
    BuildTranslationMatrixF(transform, 0.0f, 0.0f, BALLISTIC_LAUNCH_TRANSLATION);
    BuildDirectionUpOrientationMatrixF(orientation,
                                       direction.values[0],
                                       direction.values[1],
                                       direction.values[2],
                                       -racer->gravity.acceleration[0],
                                       -racer->gravity.acceleration[1],
                                       -racer->gravity.acceleration[2]);
    MultiplyMatrices4x4AliasSafe(transform, orientation, orientation);
    BuildXRotationMatrixDegrees(transform, BALLISTIC_LAUNCH_ROTATION);
    CopyMatrixWithAddedTranslation(transform, translated, offset[0], offset[1], offset[2]);
    MultiplyMatrices4x4AliasSafe(translated, orientation, transform);
    point.values[0] = 0.0f;
    point.values[1] = 0.0f;
    point.values[2] = 0.0f;
    TransformPointByAffineMatrix(transform, point.values, object->position.values);
    point.values[0] = 0.0f;
    point.values[1] = g_flBallisticDirectionSample;
    point.values[2] = 0.0f;
    TransformPointByAffineMatrix(transform, point.values, rearPoint.values);
    {
        f32 x, y, z;
        x = object->position.values[0] - rearPoint.values[0];
        y = object->position.values[1] - rearPoint.values[1];
        z = object->position.values[2] - rearPoint.values[2];
        direction.values[0] = x;
        direction.values[1] = y;
        direction.values[2] = z;
    }
    guNormalize(&direction.values[0], &direction.values[1], &direction.values[2]);
    {
        f32 x, y, z;
        f64 launchX, launchY, launchZ;
        x = object->position.values[0];
        y = object->position.values[1];
        z = object->position.values[2];
        object->position.values[0] = x + origin[0];
        object->position.values[1] = y + origin[1];
        launchX = direction.values[0] * BALLISTIC_LAUNCH_SPEED;
        object->position.values[2] = z + origin[2];
        launchY = direction.values[1] * BALLISTIC_LAUNCH_SPEED;
        object->velocity.values[0] =
            launchX + (f64)(racer->weaponAimDirection[0] * object->inheritedSpeed);
        launchZ = direction.values[2] * BALLISTIC_LAUNCH_SPEED;
        object->velocity.values[1] =
            launchY + (f64)(racer->weaponAimDirection[1] * object->inheritedSpeed);
        object->velocity.values[2] =
            launchZ + (f64)(racer->weaponAimDirection[2] * object->inheritedSpeed);
    }
    object->lifetime = BALLISTIC_INITIAL_LIFETIME;
    object->collisionDelay = BALLISTIC_INITIAL_COLLISION_DELAY;
    object->phase = BALLISTIC_PROJECTILE_FLYING;
    object->trailUp = *(ProjectileVector3 *)racer->upVector;
    object->cachedTrailBufferIndex = BALLISTIC_UNCACHED_BUFFER;
    object->trailWriteIndex = 0;
    object->trailPointCount = PROJECTILE_TRAIL_POINT_CAPACITY;
    object->unrecovered21c = 0;
    object->trailAngle = GenerateBoundedGameRandom(BALLISTIC_INITIAL_ANGLE_RANGE);
    if ((u16)GenerateBoundedGameRandom(BALLISTIC_TRAIL_TURN_CHOICES)) {
        object->trailAngleStep = BALLISTIC_INITIAL_ANGLE_STEP;
    } else {
        object->trailAngleStep = -BALLISTIC_INITIAL_ANGLE_STEP;
    }
    radius = &object->trailMaximumRadius;
    *radius = g_flBallisticInitialTrailRadius;
    object->trailRadiusRestart = -(*radius * g_dBallisticTrailRestartFraction);
    object->trailRadiusStep = g_flBallisticInitialRadiusStep;
    object->cachedTrailVertices = 0;
    for (pointIndex = 0; pointIndex < PROJECTILE_TRAIL_POINT_CAPACITY; pointIndex++) {
        object->trailPositions[pointIndex].values[0] = 0.0f;
        object->trailPositions[pointIndex].values[1] = 0.0f;
        object->trailPositions[pointIndex].values[2] = 0.0f;
        for (side = 0; side < PROJECTILE_TRAIL_SIDES; side++) {
            object->trailNormals[side][pointIndex][0] = 0;
            object->trailNormals[side][pointIndex][1] = 0;
            object->trailNormals[side][pointIndex][2] = 0;
        }
    }
    object->activePathSample = racer->trackProbe.path.activeSample;
    object->pathNodes[0] = racer->trackProbe.path.nodeIndices[0];
    object->pathNodes[1] = racer->trackProbe.path.nodeIndices[1];
    object->lensFlareIndex = AcquireReusableLensFlareAtPosition(slot->position.values);
}
