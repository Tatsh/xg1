#include "n64/combateffect.h"
#include "n64/drafts/collisiontrail.h"
#include "n64/drafts/weaponrender_types.h"
#include "n64/weaponcontroller.h"

void UpdateRacerCollisionTrail(RacerCollisionTrailPrefixCandidate *object, void *previous) {
    f32 orientation[4][4];
    f32 point[3];
    f32 transformed[3];
    ProjectileVector3 movement;
    f32 radii[COLLISION_TRAIL_POINT_CAPACITY];
    RacerPhysicsStateCandidate *owner;
    RacerPhysicsStateCandidate *other;
    RacerWeaponControllerCandidate *controller;
    f32 sine, cosine;
    f32 distance, nearestRadius, velocityScale;
    s32 i, side, angle, nearest, pointIndex;
    f32 *newPoint;
    s16 *normal;

    (void)previous;
    owner = object->owner;
    controller = owner->weaponController;
    CalculateWeaponAttachmentDisplacement((SceneObject *)controller);
    controller->renderable.position[0] += owner->chassisEndpoints[1][0];
    controller->renderable.position[1] += owner->chassisEndpoints[1][1];
    controller->renderable.position[2] += owner->chassisEndpoints[1][2];
    BuildDirectionUpOrientationMatrixF(orientation,
                                       owner->weaponAimDirection[0],
                                       owner->weaponAimDirection[1],
                                       owner->weaponAimDirection[2],
                                       controller->upVector[0],
                                       controller->upVector[1],
                                       controller->upVector[2]);
    point[0] = 0;
    point[1] = 0;
    point[2] = 0;
    TransformPointByAffineMatrix(orientation, point, transformed);
    object->position[0] = controller->renderable.position[0] + transformed[0];
    object->position[1] = controller->renderable.position[1] + transformed[1];
    object->position[2] = controller->renderable.position[2] + transformed[2];
    if ((f64)owner->boostStrength < COLLISION_TRAIL_MINIMUM_BOOST) {
        owner->boostStrength = COLLISION_TRAIL_MINIMUM_BOOST_FLOAT;
    }
    if (object->remainingTicks != 0) {
        object->remainingTicks = (s32)((u32)object->remainingTicks - 1);
    } else {
        g_nCombatEffectRemovalRequested = 1;
    }
    object->updateTrail ^= 1;
    if (object->updateTrail) {
        object->trailWriteIndex++;
        if (object->trailWriteIndex >= object->trailPointCount) {
            object->trailWriteIndex = 0;
        }
        pointIndex = object->trailWriteIndex;
        newPoint = object->trailPositions[pointIndex];
        newPoint[0] = 0;
        newPoint[1] = 0;
        newPoint[2] = 0;
        movement = *(ProjectileVector3 *)owner->weaponAimDirection;
        movement.values[0] *= COLLISION_TRAIL_MOTION_STEP;
        movement.values[1] *= COLLISION_TRAIL_MOTION_STEP;
        movement.values[2] *= COLLISION_TRAIL_MOTION_STEP;
        angle = object->trailAngle;
        for (side = 0; side < COLLISION_TRAIL_SIDES; side++) {
            sine = sins((u16)angle);
            cosine = coss((u16)angle);
            point[0] = (owner->lateralDirection[0] * cosine + owner->upVector[0] * sine) *
                       COLLISION_TRAIL_TRIG_SCALE;
            point[1] = (owner->lateralDirection[1] * cosine + owner->upVector[1] * sine) *
                       COLLISION_TRAIL_TRIG_SCALE;
            point[2] = (owner->lateralDirection[2] * cosine + owner->upVector[2] * sine) *
                       COLLISION_TRAIL_TRIG_SCALE;
            NormalizeVectorComponentsUnchecked(&point[0], &point[1], &point[2]);
            normal = object->trailNormals[side][pointIndex];
            normal[0] = point[0] * COLLISION_TRAIL_STORED_NORMAL_SCALE;
            normal[1] = point[1] * COLLISION_TRAIL_STORED_NORMAL_SCALE;
            normal[2] = point[2] * COLLISION_TRAIL_STORED_NORMAL_SCALE;
            angle = (angle + COLLISION_TRAIL_SIDE_ANGLE) & COLLISION_TRAIL_ANGLE_MASK;
        }
        object->trailAngle = (s32)((u32)object->trailAngle + (u32)object->trailAngleStep);
        if (GenerateBoundedGameRandom(COLLISION_TRAIL_RANDOM_TURN_BOUND) & 1) {
            object->trailAngleStep = (s32)(0U - (u32)object->trailAngleStep);
        }
        object->trailAngle = (u16)object->trailAngle;
    }
    for (i = 0; i < COLLISION_TRAIL_POINT_CAPACITY; i++) {
        if (i != object->trailWriteIndex &&
            object->remainingTicks >= COLLISION_TRAIL_POINT_CAPACITY && object->updateTrail) {
            object->trailPositions[i][0] -= movement.values[0];
            object->trailPositions[i][1] -= movement.values[1];
            object->trailPositions[i][2] -= movement.values[2];
        }
        point[0] = object->trailPositions[i][0];
        point[1] = object->trailPositions[i][1];
        point[2] = object->trailPositions[i][2];
        radii[i] = __builtin_sqrtf(point[0] * point[0] + point[1] * point[1] + point[2] * point[2]);
    }
    for (i = 0; i < g_nCollisionRacerLimit; i++) {
        other = &g_adRacerPhysicsStates[i];
        if (other == owner) {
            continue;
        }
        point[0] = other->position[0] - object->position[0];
        point[1] = other->position[1] - object->position[1];
        point[2] = other->position[2] - object->position[2];
        distance = __builtin_sqrtf(point[0] * point[0] + point[1] * point[1] + point[2] * point[2]);
        nearestRadius = COLLISION_TRAIL_SEARCH_RADIUS;
        nearest = COLLISION_TRAIL_NO_POINT;
        for (pointIndex = 0; pointIndex < COLLISION_TRAIL_POINT_CAPACITY; pointIndex++) {
            if (distance < radii[pointIndex] && radii[pointIndex] < nearestRadius) {
                nearest = pointIndex;
                nearestRadius = radii[pointIndex];
            }
        }
        if (nearest != COLLISION_TRAIL_NO_POINT) {
            point[0] =
                other->position[0] - (object->trailPositions[nearest][0] + object->position[0]);
            point[1] =
                other->position[1] - (object->trailPositions[nearest][1] + object->position[1]);
            point[2] =
                other->position[2] - (object->trailPositions[nearest][2] + object->position[2]);
            distance =
                __builtin_sqrtf(point[0] * point[0] + point[1] * point[1] + point[2] * point[2]);
            if ((f64)distance < COLLISION_TRAIL_COLLISION_RADIUS) {
                ApplyRacerImpactDamage(other, point, COLLISION_TRAIL_DAMAGE);
                velocityScale = (f64)other->health * COLLISION_TRAIL_HEALTH_SPEED_SCALE;
                other->velocity[0] *= velocityScale;
                other->velocity[1] *= velocityScale;
                other->velocity[2] *= velocityScale;
                other->previousVelocity[0] *= velocityScale;
                other->previousVelocity[1] *= velocityScale;
                other->previousVelocity[2] *= velocityScale;
                other->inputEffectFrames = COLLISION_TRAIL_IMPACT_FRAMES;
            }
        }
    }
}
