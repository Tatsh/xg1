#include "n64/frontend/proceduralheat.h"

void PrepareProceduralHeatTexturesForFrame(const RacerCameraState *camera,
                                           ProceduralHeatPool *pool,
                                           s32 bufferIndex) {
    s32 index;

    if (pool->styleCount != 0 && pool->cachedBufferIndex != bufferIndex) {
        pool->cachedBufferIndex = bufferIndex;
        for (index = 0; index < pool->styleCount; index++) {
            ConvertHeatIntensityToRenderTextures(&pool->styles[index].view);
        }
    }
}
