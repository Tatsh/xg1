#include "common/random.h"
#include "n64/frontend/proceduralheat.h"
#include "n64/graphics/raceviewport.h"
#include "n64/scene/sceneallocation.h"
#include "n64/scene/sceneobjectload.h"

enum {
    HEAT_POOL_RENDER_UNCULLED = 8,
    HEAT_POOL_INITIAL_RANDOM_RANGE = 64,
    HEAT_POOL_INITIAL_RANDOM_BIAS = 256
};

void InitializeProceduralHeatTexturePool(void) {
    ProceduralHeatPool *pool;
    s32 index;

    pool = AllocateSceneObject(sizeof(*pool));
    if (pool != 0) {
        pool->renderable.scene.update = (SceneObjectUpdate *)UpdateProceduralHeatTextureSources;
        pool->renderable.scene.render = (SceneObjectRender *)PrepareProceduralHeatTexturesForFrame;
        pool->renderable.position[0] = 0;
        pool->renderable.position[1] = 0;
        pool->renderable.position[2] = 0;
        pool->styleCount = 0;
        pool->renderable.flags |= HEAT_POOL_RENDER_UNCULLED;
        pool->cachedBufferIndex = g_nViewportMatrixBank;
        for (index = 0; index < PROCEDURAL_HEAT_STYLE_CAPACITY; index++) {
            pool->styles[index].view.colorTexture = 0;
            pool->styles[index].view.intensity = 0;
            pool->styles[index].view.detailTexture = 0;
            pool->styles[index].unrecoveredResetState[0] = 0;
            pool->styles[index].unrecoveredResetState[1] =
                GenerateBoundedGameRandom(HEAT_POOL_INITIAL_RANDOM_RANGE) +
                HEAT_POOL_INITIAL_RANDOM_BIAS;
        }
        g_pProceduralHeatPool = pool;
    }
}
