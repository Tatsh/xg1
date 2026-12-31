#include "n64/scene/lensflareload.h"

#include "n64/race/racerphysics.h"
#include "n64/scene/lensflareproject.h"
#include "n64/scene/sceneallocation.h"

enum { LENS_FLARE_CREATE_PLAYER_LIMIT = 2, LENS_FLARE_POOL_ACTIVE = 1, LENS_FLARE_SCENE_FLAGS = 8 };

s32 LoadSceneLensFlareSource(const void *recordData,
                             s32 kindArg,
                             ReusableLensFlarePoolPrefix *poolArg,
                             s32 slotArg) {
    LensFlareSource *source;
    LensFlarePlacementRecord *record = (LensFlarePlacementRecord *)recordData;
    ReusableLensFlarePoolPrefix *pool = poolArg;
    s32 slot = slotArg;
    s32 kind = kindArg;
    u8 *color;
    f32 up;
    u32 flags;
    s32 index;

    if (g_nRaceLocalPlayerCount >= LENS_FLARE_CREATE_PLAYER_LIMIT ||
        g_nLensFlareSourceCount >= LENS_FLARE_SOURCE_CAPACITY) {
        return sizeof(*record);
    }
    source = AllocateSceneObject(sizeof(*source));
    if (!source) {
        return sizeof(*record);
    }
    up = 1.0f;
    flags = source->renderable.flags;
    source->renderable.scene.update = UpdateSceneLensFlareSource;
    source->renderable.scene.render = (SceneObjectRender *)ProjectLensFlareSourceForView;
    source->renderable.flags = flags | LENS_FLARE_SCENE_FLAGS;
    source->renderable.position[0] = record->position[0];
    source->renderable.position[1] = record->position[1];
    source->renderable.position[2] = record->position[2];
    source->kind = kind;
    color = record->color;
    source->color[0] = color[0];
    source->color[1] = color[1];
    source->color[2] = color[2];
    source->disabled = record->disabled;
    for (index = 0; index < LENS_FLARE_VIEW_COUNT; index++) {
        source->views[index].projected[0] = 0;
        source->views[index].projected[1] = 0;
        source->views[index].projected[2] = 0;
        source->views[index].distanceFade = 0;
        source->views[index].visibility = 0;
        source->views[index].projectedVisible = 0;
        source->views[index].occluded = 0;
        source->views[index].up[0] = 0;
        source->views[index].up[1] = up;
        source->views[index].up[2] = 0;
    }
    g_adLensFlareSources[g_nLensFlareSourceCount++] = source;
    if (pool) {
        pool->sources[slot] = source;
        pool->active[slot] = LENS_FLARE_POOL_ACTIVE;
    }
    return sizeof(*record);
}
