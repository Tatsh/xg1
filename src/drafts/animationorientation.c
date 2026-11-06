#include "animationorientation.h"

static __inline__ s32 TryBuildAnimationUpVector(f64 referenceX,
                                                f64 referenceY,
                                                f64 referenceZ,
                                                f64 forwardX,
                                                f64 forwardY,
                                                f64 forwardZ,
                                                f64 up[3]) {
    CalculateCrossProduct3(
        referenceX, referenceY, referenceZ, forwardX, forwardY, forwardZ, &up[0], &up[1], &up[2]);
    if (ANIMATION_VECTOR_SQUARED(up) < ANIMATION_DIRECTION_MINIMUM_SQUARED) {
        return 0;
    }
    CalculateCrossProduct3(
        forwardX, forwardY, forwardZ, up[0], up[1], up[2], &up[0], &up[1], &up[2]);
    NormalizeVectorComponentsWithForwardFallback(&up[0], &up[1], &up[2]);
    return 1;
}

/* @stub Exact instruction matching remains unfinished. */
void UpdateSceneAnimationSlotOrientation(SceneAnimationSlot *slot,
                                         SceneAnimationSlot *target,
                                         s32 firstFrame,
                                         s32 secondFrame,
                                         f32 fraction) {
    f32 rotation[4][4];
    SceneAnimationBezierPoints firstPoints;
    SceneAnimationBezierPoints secondPoints;
    f64 firstPosition[3];
    f64 secondPosition[3];
    f32 transformed[3];
    f32 secondStartRoll;
    f32 secondEndRoll;
    s32 *firstCoordinates;
    s32 *secondCoordinates;
    SceneAnimationFrameKey *firstFrameKey;
    SceneAnimationFrameKey *secondFrameKey;
    SceneAnimationScalarKey *firstKey;
    SceneAnimationScalarKey *secondKey;
    SceneAnimationScalarKey *firstNext;
    SceneAnimationScalarKey *secondNext;
    f64 firstWeight;
    f64 secondWeight;
    f64 firstParameter;
    f64 secondParameter;
    f64 x, y, z;
    f64 roll;
    s32 i;

    firstFrameKey = slot->frameKeys ? &slot->frameKeys[firstFrame] : 0;
    secondFrameKey = slot->frameKeys ? &slot->frameKeys[secondFrame] : 0;
    firstKey = slot->scalarKeys;
    secondKey = firstKey;
    if (firstFrameKey) {
        firstKey += firstFrameKey->keyIndex;
    }
    if (secondFrameKey) {
        secondKey += secondFrameKey->keyIndex;
    }
    firstNext = firstFrameKey ? firstKey + 1 : firstKey;
    secondNext = secondFrameKey ? secondKey + 1 : secondKey;
    slot->orientationEnabled = firstKey->flags & ANIMATION_ORIENTATION_ENABLED;
    if (slot->orientationEnabled) {
        firstWeight =
            firstFrameKey ? firstFrameKey->scalarFraction * ANIMATION_KEY_FRACTION_SCALE : 0.0;
        secondWeight =
            secondFrameKey ? secondFrameKey->scalarFraction * ANIMATION_KEY_FRACTION_SCALE : 0.0;
        slot->scale = (firstKey->scale * (1.0 - firstWeight) + firstNext->scale * firstWeight) *
                          ANIMATION_OBJECT_SCALE * (1.0 - fraction) +
                      (secondKey->scale * (1.0 - secondWeight) + secondNext->scale * secondWeight) *
                          ANIMATION_OBJECT_SCALE * fraction;
        if (target) {
            if (target->frameKeys) {
                firstParameter =
                    target->frameKeys[firstFrame].positionFraction * ANIMATION_KEY_FRACTION_SCALE;
                secondParameter =
                    target->frameKeys[secondFrame].positionFraction * ANIMATION_KEY_FRACTION_SCALE;
                firstCoordinates =
                    target->motionKeys[target->frameKeys[firstFrame].keyIndex].curved.position;
                secondCoordinates =
                    target->motionKeys[target->frameKeys[secondFrame].keyIndex].curved.position;
                for (i = 0; i < ANIMATION_BEZIER_COORDINATES; i++) {
                    firstPoints.coordinates[i] = firstCoordinates[i] * ANIMATION_POSITION_SCALE;
                    secondPoints.coordinates[i] = secondCoordinates[i] * ANIMATION_POSITION_SCALE;
                }
                EvaluateCubicBezierPosition(firstPoints.points, firstParameter, firstPosition);
                EvaluateCubicBezierPosition(secondPoints.points, secondParameter, secondPosition);
                firstPosition[0] =
                    firstPosition[0] * (1.0 - fraction) + secondPosition[0] * fraction;
                firstPosition[1] =
                    firstPosition[1] * (1.0 - fraction) + secondPosition[1] * fraction;
                firstPosition[2] =
                    firstPosition[2] * (1.0 - fraction) + secondPosition[2] * fraction;
            } else {
                for (i = 0; i < 3; i++) {
                    firstPosition[i] =
                        target->motionKeys->fixed.position[i] * ANIMATION_POSITION_SCALE;
                }
            }
            x = firstPosition[0] - slot->position[0];
            y = firstPosition[1] - slot->position[1];
            z = firstPosition[2] - slot->position[2];
        } else {
            if (slot->frameKeys) {
                firstParameter = firstFrameKey->directionFraction * ANIMATION_KEY_FRACTION_SCALE;
                secondParameter = secondFrameKey->directionFraction * ANIMATION_KEY_FRACTION_SCALE;
                firstCoordinates = slot->motionKeys[firstFrameKey->keyIndex].curved.direction;
                secondCoordinates = slot->motionKeys[secondFrameKey->keyIndex].curved.direction;
                for (i = 0; i < ANIMATION_BEZIER_COORDINATES; i++) {
                    firstPoints.coordinates[i] = firstCoordinates[i] * ANIMATION_POSITION_SCALE;
                    secondPoints.coordinates[i] = secondCoordinates[i] * ANIMATION_POSITION_SCALE;
                }
                EvaluateCubicBezierPosition(firstPoints.points, firstParameter, firstPosition);
                EvaluateCubicBezierPosition(secondPoints.points, secondParameter, secondPosition);
                firstPosition[0] =
                    firstPosition[0] * (1.0 - fraction) + secondPosition[0] * fraction;
                firstPosition[1] =
                    firstPosition[1] * (1.0 - fraction) + secondPosition[1] * fraction;
                firstPosition[2] =
                    firstPosition[2] * (1.0 - fraction) + secondPosition[2] * fraction;
            } else {
                for (i = 0; i < 3; i++) {
                    firstPosition[i] =
                        slot->motionKeys->fixed.direction[i] * ANIMATION_POSITION_SCALE;
                }
            }
            x = firstPosition[0];
            y = firstPosition[1];
            z = firstPosition[2];
        }
        if (x * x + y * y + z * z > ANIMATION_DIRECTION_MINIMUM_SQUARED) {
            slot->forward[0] = x;
            slot->forward[1] = y;
            slot->forward[2] = z;
        }
        NormalizeVectorComponentsWithForwardFallback(
            &slot->forward[0], &slot->forward[1], &slot->forward[2]);
        if (!TryBuildAnimationUpVector(
                0.0, 0.0, 1.0, slot->forward[0], slot->forward[1], slot->forward[2], slot->up) &&
            !TryBuildAnimationUpVector(
                1.0, 0.0, 0.0, slot->forward[0], slot->forward[1], slot->forward[2], slot->up)) {
            TryBuildAnimationUpVector(
                0.0, 1.0, 0.0, slot->forward[0], slot->forward[1], slot->forward[2], slot->up);
        }
        transformed[0] = firstKey->roll * ANIMATION_ROLL_SCALE;
        transformed[1] = firstNext->roll * ANIMATION_ROLL_SCALE;
        secondStartRoll = secondKey->roll * ANIMATION_ROLL_SCALE;
        secondEndRoll = secondNext->roll * ANIMATION_ROLL_SCALE;
        while (transformed[0] - transformed[1] > ANIMATION_ROLL_HALF_TURN) {
            transformed[0] -= ANIMATION_ROLL_FULL_TURN;
        }
        while (transformed[1] - transformed[0] > ANIMATION_ROLL_HALF_TURN) {
            transformed[1] -= ANIMATION_ROLL_FULL_TURN;
        }
        while (secondStartRoll - secondEndRoll > ANIMATION_ROLL_HALF_TURN) {
            secondStartRoll -= ANIMATION_ROLL_FULL_TURN;
        }
        while (secondEndRoll - secondStartRoll > ANIMATION_ROLL_HALF_TURN) {
            secondEndRoll -= ANIMATION_ROLL_FULL_TURN;
        }
        roll = (transformed[0] * (1.0 - firstWeight) + transformed[1] * firstWeight) *
                   (1.0 - fraction) +
               (secondStartRoll * (1.0 - secondWeight) + secondEndRoll * secondWeight) * fraction;
        guRotateF(rotation, -roll, slot->forward[0], slot->forward[1], slot->forward[2]);
        guMtxXFMF(rotation,
                  slot->up[0],
                  slot->up[1],
                  slot->up[2],
                  &transformed[0],
                  &transformed[1],
                  &transformed[2]);
        slot->up[0] = transformed[0];
        slot->up[1] = transformed[1];
        slot->up[2] = transformed[2];
    }
}
