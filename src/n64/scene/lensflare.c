#include "n64/scene/lensflare.h"

#include "n64/runtime/graphicsmemory.h"

void RenderLensFlaresForView(s32 viewIndex) {
    s32 index;
    s32 initialized = 0;

    for (index = 0; index < g_nLensFlareSourceCount; index++) {
        RenderLensFlareSourceForView(g_adLensFlareSources[index], viewIndex, &initialized);
    }
    if (initialized) {
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_2CYCLE);
        gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_PERSP);
    }
}
