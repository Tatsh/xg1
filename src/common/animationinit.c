#include "common/animationinit.h"

enum { ANIMATION_CURVE_MINIMUM_KEY_COUNT = 2 };

void InitializeSceneAnimationSlot(SceneAnimationSlot *slot,
                                  SceneAnimationSlotDescriptor *descriptor,
                                  u8 *resourceBase,
                                  s32 frameCount) {
    SceneAnimationBezierPoints points;
    SceneAnimationFrameKey *frameKey;
    s32 *coordinates;
    f64 parameter;
    f64 x, y, z;
    s32 i;

    slot->active = 1;
    slot->kind = descriptor->kind;
    slot->keyCount = descriptor->keyCount;
    slot->inactiveFrames = 0;
    slot->color[0] = descriptor->color[0];
    slot->color[1] = descriptor->color[1];
    slot->color[2] = descriptor->color[2];
    slot->kindParameter = descriptor->kindParameter;
    slot->scalarKeys = (SceneAnimationScalarKey *)(resourceBase + descriptor->scalarKeysOffset);
    slot->motionKeys = (SceneAnimationMotionKey *)(resourceBase + descriptor->motionKeysOffset);
    if (slot->keyCount >= ANIMATION_CURVE_MINIMUM_KEY_COUNT) {
        slot->frameKeys = (SceneAnimationFrameKey *)(resourceBase + descriptor->frameKeysOffset);
    } else {
        slot->frameKeys = 0;
    }
    slot->forward[0] = 0;
    slot->forward[1] = g_dAnimationInitialForwardY;
    slot->forward[2] = 0;
    if (slot->frameKeys) {
        for (i = 0; i < ANIMATION_BEZIER_COORDINATES; i++) {
            points.coordinates[i] =
                slot->motionKeys->curved.position[i] * g_dAnimationInitialCurvePositionScale;
        }
        EvaluateCubicBezierPosition(points.points, 0, slot->position);
        frameKey = &slot->frameKeys[frameCount > 0 ? 1 : frameCount];
        coordinates = slot->motionKeys[frameKey->keyIndex].curved.position;
        parameter = frameKey->positionFraction * g_dAnimationInitialFrameFractionScale;
        for (i = 0; i < ANIMATION_BEZIER_COORDINATES; i++) {
            points.coordinates[i] = coordinates[i] * g_dAnimationInitialSamplePositionScale;
        }
        EvaluateCubicBezierPosition(points.points, parameter, slot->previousPosition);
        slot->previousPosition[0] =
            slot->position[0] + slot->position[0] - slot->previousPosition[0];
        slot->previousPosition[1] =
            slot->position[1] + slot->position[1] - slot->previousPosition[1];
        slot->previousPosition[2] =
            slot->position[2] + slot->position[2] - slot->previousPosition[2];
    } else {
        coordinates = (s32 *)(resourceBase + descriptor->motionKeysOffset);
        for (i = 0; i < 3; i++) {
            slot->position[i] = coordinates[i] * g_dAnimationInitialFixedPositionScale;
            slot->previousPosition[i] = slot->position[i];
        }
    }
    x = slot->position[0] - slot->previousPosition[0];
    y = slot->position[1] - slot->previousPosition[1];
    z = slot->position[2] - slot->previousPosition[2];
    if (x * x + y * y + z * z > g_dAnimationInitialDirectionMinimumSquared) {
        slot->forward[0] = x;
        slot->forward[1] = y;
        slot->forward[2] = z;
    }
}
