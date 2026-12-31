#include "n64/scene/lensflareload.h"
#include "n64/scene/sceneallocation.h"
#include "n64/scene/scenehooks.h"
#include "n64/scene/sceneobjectload.h"

enum { REUSABLE_LENS_FLARE_POOL_BYTES = 240, REUSABLE_LENS_FLARE_POOL_FLAGS = 4 };

void InitializeReusableLensFlarePool(void) {
    ReusableLensFlarePoolPrefix *pool;
    s32 slot;

    pool = AllocateSceneObject(REUSABLE_LENS_FLARE_POOL_BYTES);
    if (pool != 0) {
        pool->renderable.flags = REUSABLE_LENS_FLARE_POOL_FLAGS;
        pool->renderable.scene.update = (SceneObjectUpdate *)UpdateReusableLensFlarePoolNoOp;
        pool->renderable.scene.render = 0;
        pool->renderable.position[0] = 0;
        pool->renderable.position[1] = 0;
        pool->renderable.position[2] = 0;
        for (slot = 0; slot < LENS_FLARE_REUSABLE_CAPACITY; slot++) {
            pool->sources[slot] = 0;
            pool->active[slot] = 0;
            pool->available[slot] = 1;
            LoadSceneLensFlareSource(&g_sDefaultReusableLensFlarePlacement, 0, pool, slot);
        }
        pool->active[LENS_FLARE_REUSABLE_CAPACITY] = 0;
        g_pReusableLensFlarePool = pool;
    }
}
