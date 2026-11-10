#include "common/animationposition.h"

void InterpolateSceneAnimationSlotPosition(SceneAnimationSlot *slot,
                                           s32 firstFrame,
                                           s32 secondFrame,
                                           f32 fraction) {
    SceneAnimationBezierPoints firstPoints;
    SceneAnimationBezierPoints secondPoints;
    f64 firstPosition[3];
    f64 secondPosition[3];
    s32 *firstCoordinates;
    s32 *secondCoordinates;
    SceneAnimationFrameKey *firstKey;
    SceneAnimationFrameKey *secondKey;
    f64 firstParameter;
    f64 secondParameter;
    f64 x, y, z;
    s32 i;

    slot->previousPosition[0] = slot->position[0];
    slot->previousPosition[1] = slot->position[1];
    slot->previousPosition[2] = slot->position[2];
    if (slot->frameKeys) {
        firstKey = slot->frameKeys + firstFrame;
        secondKey = slot->frameKeys + secondFrame;
        firstParameter = firstKey->positionFraction * ANIMATION_KEY_FRACTION_SCALE;
        secondParameter = secondKey->positionFraction * ANIMATION_KEY_FRACTION_SCALE;
        firstCoordinates = slot->motionKeys[firstKey->keyIndex].curved.position;
        secondCoordinates = slot->motionKeys[secondKey->keyIndex].curved.position;
        for (i = 0; i < ANIMATION_BEZIER_COORDINATES; i++) {
            firstPoints.coordinates[i] = firstCoordinates[i] * ANIMATION_POSITION_SCALE;
            secondPoints.coordinates[i] = secondCoordinates[i] * ANIMATION_POSITION_SCALE;
        }
        EvaluateCubicBezierPosition(firstPoints.points, firstParameter, firstPosition);
        EvaluateCubicBezierPosition(secondPoints.points, secondParameter, secondPosition);
        slot->position[0] = firstPosition[0] * (1.0 - fraction) + secondPosition[0] * fraction;
        slot->position[1] = firstPosition[1] * (1.0 - fraction) + secondPosition[1] * fraction;
        slot->position[2] = firstPosition[2] * (1.0 - fraction) + secondPosition[2] * fraction;
    }
    x = slot->position[0] - slot->previousPosition[0];
    y = slot->position[1] - slot->previousPosition[1];
    z = slot->position[2] - slot->previousPosition[2];
    if (x * x + y * y + z * z > ANIMATION_DIRECTION_MINIMUM_SQUARED) {
        slot->forward[0] = x;
        slot->forward[1] = y;
        slot->forward[2] = z;
    }
}
