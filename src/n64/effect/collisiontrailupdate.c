#include "n64/effect/collisiontrail.h"
#include "n64/effect/combateffect.h"
#include "n64/weapon/weaponcontroller.h"
#include "n64/weapon/weaponrender_types.h"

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
    s32 i, angle, nearest, pointIndex, candidate;
    RacerCollisionTrailPrefixCandidate *trail;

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
    trail = object;
    if ((f64)owner->boostStrength < COLLISION_TRAIL_MINIMUM_BOOST) {
        owner->boostStrength = COLLISION_TRAIL_MINIMUM_BOOST_FLOAT;
    }
    if (object->remainingTicks != 0) {
        object->remainingTicks = (s32)((u32)object->remainingTicks - 1);
    } else {
        g_nCombatEffectRemovalRequested = 1;
    }
    trail->updateTrail ^= 1;
    if (trail->updateTrail) {
        trail->trailWriteIndex++;
        if (trail->trailWriteIndex >= trail->trailPointCount) {
            trail->trailWriteIndex = 0;
        }
        pointIndex = trail->trailWriteIndex;

        trail->trailPositions[pointIndex][0] = 0;
        trail->trailPositions[pointIndex][1] = 0;
        trail->trailPositions[pointIndex][2] = 0;
        movement = *(ProjectileVector3 *)owner->weaponAimDirection;
        movement.values[0] *= COLLISION_TRAIL_MOTION_STEP;
        movement.values[1] *= COLLISION_TRAIL_MOTION_STEP;
        movement.values[2] *= COLLISION_TRAIL_MOTION_STEP;
        angle = trail->trailAngle;
        for (i = 0; i < COLLISION_TRAIL_SIDES; i++) {
            sine = sins((u16)angle);
            cosine = coss((u16)angle);
            point[0] = (owner->lateralDirection[0] * cosine + owner->upVector[0] * sine) *
                       COLLISION_TRAIL_TRIG_SCALE;
            point[1] = (owner->lateralDirection[1] * cosine + owner->upVector[1] * sine) *
                       COLLISION_TRAIL_TRIG_SCALE;
            point[2] = (owner->lateralDirection[2] * cosine + owner->upVector[2] * sine) *
                       COLLISION_TRAIL_TRIG_SCALE;
            NormalizeVectorComponentsUnchecked(&point[0], &point[1], &point[2]);

            trail->trailNormals[i][pointIndex][0] = point[0] * COLLISION_TRAIL_STORED_NORMAL_SCALE;
            trail->trailNormals[i][pointIndex][1] = point[1] * COLLISION_TRAIL_STORED_NORMAL_SCALE;
            trail->trailNormals[i][pointIndex][2] = point[2] * COLLISION_TRAIL_STORED_NORMAL_SCALE;
            angle += COLLISION_TRAIL_SIDE_ANGLE;
            angle &= COLLISION_TRAIL_ANGLE_MASK;
        }
        trail->trailAngle = (s32)((u32)trail->trailAngle + (u32)trail->trailAngleStep);
        if (GenerateBoundedGameRandom(COLLISION_TRAIL_RANDOM_TURN_BOUND) & 1) {
            trail->trailAngleStep = (s32)(0U - (u32)trail->trailAngleStep);
        }
        trail->trailAngle = (u16)trail->trailAngle;
    }
    pointIndex = trail->trailWriteIndex;
    for (i = 0; i < COLLISION_TRAIL_POINT_CAPACITY; i++) {
        if (i != pointIndex && trail->remainingTicks >= COLLISION_TRAIL_POINT_CAPACITY &&
            trail->updateTrail) {
            trail->trailPositions[i][0] -= movement.values[0];
            trail->trailPositions[i][1] -= movement.values[1];
            trail->trailPositions[i][2] -= movement.values[2];
        }
        point[0] = trail->trailPositions[i][0];
        point[1] = trail->trailPositions[i][1];
        point[2] = trail->trailPositions[i][2];
        radii[i] = __builtin_sqrtf(point[0] * point[0] + point[1] * point[1] + point[2] * point[2]);
    }
    for (i = 0; i < g_nCollisionRacerLimit; i++) {
        other = &g_adRacerPhysicsStates[i];
        if (other == owner) {
            continue;
        }
        nearestRadius = COLLISION_TRAIL_SEARCH_RADIUS;
        nearest = COLLISION_TRAIL_NO_POINT;
        candidate = 0;
        point[0] = other->position[0] - object->position[0];
        point[1] = other->position[1] - object->position[1];
        point[2] = other->position[2] - object->position[2];
        distance = __builtin_sqrtf(point[0] * point[0] + point[1] * point[1] + point[2] * point[2]);
        for (; candidate < COLLISION_TRAIL_POINT_CAPACITY; candidate++) {
            if (distance < radii[candidate] && radii[candidate] < nearestRadius) {
                nearest = candidate;
                nearestRadius = radii[candidate];
            }
        }
        if (nearest != COLLISION_TRAIL_NO_POINT) {
            point[0] =
                other->position[0] - (trail->trailPositions[nearest][0] + object->position[0]);
            point[1] =
                other->position[1] - (trail->trailPositions[nearest][1] + object->position[1]);
            point[2] =
                other->position[2] - (trail->trailPositions[nearest][2] + object->position[2]);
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
