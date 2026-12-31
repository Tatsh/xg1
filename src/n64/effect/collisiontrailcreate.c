#include "common/random.h"
#include "n64/effect/collisiontrail.h"
#include "n64/track/recoveryportal.h"

void CreateRacerCollisionTrail(RacerPhysicsStateCandidate *racer) {
    RacerCollisionTrailPrefixCandidate *object;
    RacerCollisionTrailPrefixCandidate *slot;
    volatile f32 *radius;
    s32 point;
    s32 side;

    slot = AllocateCombatEffectSlot(racer->nWeaponCode);
    if (slot == 0) {
        return;
    }
    slot->update = UpdateRacerCollisionTrail;
    slot->render = RenderRacerCollisionTrail;
    slot->flags |= COLLISION_TRAIL_POOL_FLAGS;
    __builtin_memcpy(slot->position, racer->chassisEndpoints[1], sizeof(slot->position));
    object = slot;
    object->owner = racer;
    object->weaponType = racer->nWeaponCode;
    object->trailWriteIndex = 0;
    object->trailPointCount = COLLISION_TRAIL_POINT_CAPACITY;
    object->updateTrail = 0;
    object->trailAngle = GenerateBoundedGameRandom(COLLISION_TRAIL_INITIAL_ANGLE_BOUND);
    if (GenerateBoundedGameRandom(COLLISION_TRAIL_RANDOM_TURN_BOUND)) {
        object->trailAngleStep = COLLISION_TRAIL_INITIAL_ANGLE_STEP;
    } else {
        object->trailAngleStep = -COLLISION_TRAIL_INITIAL_ANGLE_STEP;
    }
    radius = &object->trailMaximumRadius;
    *radius = g_flCollisionTrailMaximumRadius;
    object->trailRadiusAfterMaximumStep =
        (f32)(-((f64)*radius * g_dCollisionTrailRadiusRetraction));
    object->trailRadiusStep = g_flCollisionTrailRadiusGrowth;
    object->remainingTicks = COLLISION_TRAIL_INITIAL_LIFETIME;
    for (point = 0; point < COLLISION_TRAIL_POINT_CAPACITY; point++) {
        object->trailPositions[point][0] = 0;
        object->trailPositions[point][1] = 0;
        object->trailPositions[point][2] = 0;
        for (side = 0; side < COLLISION_TRAIL_SIDES; side++) {
            object->trailNormals[side][point][0] = 0;
            object->trailNormals[side][point][1] = 0;
            object->trailNormals[side][point][2] = 0;
        }
    }
    object->cachedTrailBufferIndex = COLLISION_TRAIL_UNCACHED_BUFFER;
}
