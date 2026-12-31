#include "n64/scene/proceduralquadload.h"

#include "n64/scene/sceneallocation.h"
#include "n64/scene/scenehooks.h"
#include "n64/scene/visiblescene.h"
#include "n64/track/pathresolve.h"

enum {
    PROCEDURAL_QUAD_RECORD_BYTES = 32,
    PROCEDURAL_QUAD_STYLE_BASE = 5,
    PROCEDURAL_QUAD_STYLE_COUNT = 7
};

typedef struct {
    f32 values[3];
} ProceduralQuadVector;

s32 LoadProceduralTextureBillboard(const RaceMarkerSceneRecordCandidate *record) {
    DirectionalTexturedSceneQuad *object;
    TrackPathProbeCandidate probe;
    f32 up[3];
    ProceduralHeatStyleView *style;
    s32 selector;
    u32 flags;
    f32 *position;

    object = AllocateSceneObject(sizeof(*object));
    position = object->renderable.position;
    if (!object) {
        return PROCEDURAL_QUAD_RECORD_BYTES;
    }
    flags = object->renderable.flags;
    object->renderable.scene.update = (SceneObjectUpdate *)SkipTrackCollisionHook;
    object->renderable.scene.render = (SceneObjectRender *)RenderDirectionalTexturedSceneQuad;
    object->renderable.flags = flags | VISIBLE_SCENE_DEFERRED;
    object->renderable.position[0] = record->position.values[0];
    object->renderable.position[1] = record->position.values[1];
    object->renderable.position[2] = record->position.values[2];
    object->scale[0] = PROCEDURAL_QUAD_DEFAULT_SCALE;
    object->scale[1] = PROCEDURAL_QUAD_DEFAULT_SCALE;
    object->scale[2] = PROCEDURAL_QUAD_DEFAULT_SCALE;
    object->color[0] = record->color[0];
    object->color[1] = record->color[1];
    object->color[2] = record->color[2];
    object->scale[1] = __builtin_sqrtf(record->extent.values[0] * record->extent.values[0] +
                                       record->extent.values[1] * record->extent.values[1] +
                                       record->extent.values[2] * record->extent.values[2]) *
                       PROCEDURAL_QUAD_VERTICAL_SCALE_PER_UNIT;
    object->scale[0] = record->sizeFixed16 * PROCEDURAL_QUAD_SIZE_SCALE;
    if (object->scale[0] == 0.0) {
        object->scale[0] = PROCEDURAL_QUAD_DEFAULT_SCALE;
    }
    if (g_nSceneObjectDetachedAllocation) {
        object->direction[0] = 0;
        object->direction[1] = PROCEDURAL_QUAD_DEFAULT_SCALE;
        object->direction[2] = 0;
    } else {
        probe.nodeIndices[0] = FindClosestTrackPathNode(position[0], position[1], position[2]);
        probe.nodeIndices[1] = PATH_PROBE_MISSING_NODE;
        *(ProceduralQuadVector *)probe.initialPosition = *(ProceduralQuadVector *)position;
        probe.activeSample = 0;
        probe.progress = 0;
        ResolveTrackPathProbeBranches(&probe, position, up);
        object->direction[0] = -up[0];
        object->direction[1] = -up[1];
        object->direction[2] = -up[2];
    }
    selector = record->texture - PROCEDURAL_QUAD_STYLE_BASE;
    style =
        AcquireProceduralTextureStyle((u32)selector < PROCEDURAL_QUAD_STYLE_COUNT ? selector : 0);
    object->colorTexture = style->colorTexture;
    object->detailTexture = style->detailTexture;
    object->cachedRenderFrame = g_dwRaceHudRenderFrameCounter - 1;
    return PROCEDURAL_QUAD_RECORD_BYTES;
}
