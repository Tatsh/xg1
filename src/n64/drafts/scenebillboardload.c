#include "n64/drafts/raceinit.h"
#include "n64/drafts/visiblescene.h"
#include "n64/sceneallocation.h"
#include "n64/scenebillboard.h"
#include "n64/scenehooks.h"

const f32 g_flCameraBillboardInitialScale = 1.0f;
const f64 g_dCameraBillboardExtentScale = 0.02;

s32 LoadCameraFacingSceneBillboard(const RaceMarkerSceneRecordCandidate *record) {
    CameraFacingSceneBillboard *object;
    u32 flags;
    s32 selector;
    s32 xSquared;
    s32 ySquared;
    s32 zSquared;
    u8 blue;
    f32 initialScale;

    object = AllocateSceneObject(sizeof(*object));
    if (!object) {
        return SCENE_BILLBOARD_RECORD_BYTES;
    }
    flags = object->flags;
    initialScale = g_flCameraBillboardInitialScale;
    object->scene.update = (SceneObjectUpdate *)SkipCameraFacingBillboardUpdate;
    object->scene.render = (SceneObjectRender *)RenderCameraFacingSceneBillboard;
    object->flags = flags | VISIBLE_SCENE_DEFERRED;
    object->position[0] = (f32)record->position.values[0];
    object->position[1] = (f32)record->position.values[1];
    object->position[2] = (f32)record->position.values[2];
    object->scale[0] = initialScale;
    object->scale[1] = initialScale;
    object->scale[2] = initialScale;
    xSquared = record->extent.values[0] * record->extent.values[0];
    ySquared = record->extent.values[1] * record->extent.values[1];
    zSquared = record->extent.values[2] * record->extent.values[2];
    object->scale[0] = object->scale[1] =
        (f32)((f64)__builtin_sqrtf((f32)(xSquared + ySquared + zSquared)) *
              g_dCameraBillboardExtentScale);
    selector = record->texture - SCENE_BILLBOARD_TEXTURE_VARIANT_BASE;
    if ((u32)selector >= SCENE_BILLBOARD_TEXTURE_VARIANTS) {
        selector = 0;
    }
    object->texture = g_aabCameraBillboardTextures[selector];
    object->color[0] = record->color[0];
    object->color[1] = record->color[1];
    blue = record->color[2];
    object->color[3] = SCENE_BILLBOARD_OPAQUE_ALPHA;
    object->color[2] = blue;
    return SCENE_BILLBOARD_RECORD_BYTES;
}
