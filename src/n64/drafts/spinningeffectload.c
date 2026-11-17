#include "common/vector.h"
#include "n64/presentation.h"
#include "n64/sceneallocation.h"
#include "n64/sceneobjectload.h"
#include "n64/spinningeffectrender.h"

enum { SPINNING_EFFECT_RECORD_BYTES = 32, SPINNING_EFFECT_INITIAL_FLAGS = 3 };

#define SPINNING_EFFECT_SCALE_PER_DIRECTION_UNIT 0.02
#define SPINNING_EFFECT_ANGLE_STEP_PER_SIZE_UNIT (1.0 / 65536.0)
#define SPINNING_EFFECT_ANGLE_STEP_BIAS 5.0

s32 CreateOrientedSpinningTrackEffect(const void *source) {
    RaceMarkerSceneRecordCandidate *record = (RaceMarkerSceneRecordCandidate *)source;
    SpinningTrackEffect *object;
    f32 direction[3];
    f32 scale;
    f32 x, y, z;
    f32 xSquared, ySquared, zSquared;
    f32 angleStep;
    u32 renderFlags;

    object = AllocateSceneObject(sizeof(*object));
    if (object) {
        renderFlags = object->renderFlags;
        object->scene.update = (SceneObjectUpdate *)AdvanceSpinningTrackEffect;
        object->scene.render = (SceneObjectRender *)RenderOrientedSpinningTrackEffect;
        object->renderFlags = renderFlags | SPINNING_EFFECT_INITIAL_FLAGS;
        object->position[0] = record->position.values[0];
        object->position[1] = record->position.values[1];
        object->position[2] = record->position.values[2];
        x = record->extent.values[0];
        xSquared = x * x;
        direction[0] = x;
        y = record->extent.values[1];
        ySquared = y * y;
        direction[1] = y;
        z = record->extent.values[2];
        zSquared = z * z;
        scale = __builtin_sqrtf(xSquared + ySquared + zSquared) *
                SPINNING_EFFECT_SCALE_PER_DIRECTION_UNIT;
        direction[2] = z;
        object->scale[0] = scale;
        object->scale[1] = scale;
        object->scale[2] = scale;
        NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
        object->direction[0] = direction[0];
        object->direction[1] = direction[1];
        object->direction[2] = direction[2];
        object->upVector[0] = -direction[0];
        object->upVector[1] = direction[2];
        object->upVector[2] = direction[1];
        angleStep = (f32)record->sizeFixed16;
        angleStep = (f32)(angleStep * SPINNING_EFFECT_ANGLE_STEP_PER_SIZE_UNIT);
        angleStep = angleStep - SPINNING_EFFECT_ANGLE_STEP_BIAS;
        /* Preserve the ROM's angle-write order across the constructor stores. */
        *(volatile f32 *)&object->angle = 0;
        *(volatile f32 *)&object->angleStep = angleStep;
        object->color[0] = record->color[0];
        object->color[1] = record->color[1];
        object->color[2] = record->color[2];
        object->texturePhase = 0;
        object->textureT = 0;
        object->cachedRenderFrame = g_dwRaceHudRenderFrameCounter - 1;
    }
    return SPINNING_EFFECT_RECORD_BYTES;
}
