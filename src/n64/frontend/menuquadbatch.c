#include "n64/frontend/menuquad.h"

void FlushMenuQuadBatch(Gfx **displayList) {
    u32 index;

    if (g_dwMenuQuadBatchVertexCount != 0) {
        gSPVertex((*displayList)++, g_pMenuQuadBatchVertices, g_dwMenuQuadBatchVertexCount, 0);
        for (index = 0; index < g_dwMenuQuadBatchQuadCount; index++) {
            if (g_pMenuQuadBatchEntries[index].pixels != 0) {
                if (g_pMenuQuadBatchEntries[index].bitsPerPixel == MENU_QUAD_TEXTURE_INDEXED_4) {
                    gDPLoadTextureBlock_4b(
                        (*displayList)++,
                        g_pMenuQuadBatchEntries[index].pixels,
                        g_pMenuQuadBatchEntries[index].intensityOnly ? G_IM_FMT_I : G_IM_FMT_CI,
                        g_pMenuQuadBatchEntries[index].width,
                        g_pMenuQuadBatchEntries[index].height,
                        g_pMenuQuadBatchEntries[index].paletteIndex,
                        G_TX_CLAMP,
                        G_TX_CLAMP,
                        G_TX_NOMASK,
                        G_TX_NOMASK,
                        G_TX_NOLOD,
                        G_TX_NOLOD);
                } else if (g_pMenuQuadBatchEntries[index].bitsPerPixel ==
                           MENU_QUAD_TEXTURE_INDEXED_8) {
                    gDPLoadTextureBlock((*displayList)++,
                                        g_pMenuQuadBatchEntries[index].pixels,
                                        g_pMenuQuadBatchEntries[index].intensityOnly ? G_IM_FMT_I :
                                                                                       G_IM_FMT_CI,
                                        G_IM_SIZ_8b,
                                        g_pMenuQuadBatchEntries[index].width,
                                        g_pMenuQuadBatchEntries[index].height,
                                        g_pMenuQuadBatchEntries[index].paletteIndex,
                                        G_TX_CLAMP,
                                        G_TX_CLAMP,
                                        G_TX_NOMASK,
                                        G_TX_NOMASK,
                                        G_TX_NOLOD,
                                        G_TX_NOLOD);
                } else if (g_pMenuQuadBatchEntries[index].bitsPerPixel ==
                           MENU_QUAD_TEXTURE_RGBA_16) {
                    gDPLoadTextureBlock((*displayList)++,
                                        g_pMenuQuadBatchEntries[index].pixels,
                                        G_IM_FMT_RGBA,
                                        G_IM_SIZ_16b,
                                        g_pMenuQuadBatchEntries[index].width,
                                        g_pMenuQuadBatchEntries[index].height,
                                        g_pMenuQuadBatchEntries[index].paletteIndex,
                                        G_TX_CLAMP,
                                        G_TX_CLAMP,
                                        G_TX_NOMASK,
                                        G_TX_NOMASK,
                                        G_TX_NOLOD,
                                        G_TX_NOLOD);
                }
            }
            gSP2Triangles((*displayList)++,
                          g_pMenuQuadBatchEntries[index].vertices[0],
                          g_pMenuQuadBatchEntries[index].vertices[1],
                          g_pMenuQuadBatchEntries[index].vertices[2],
                          0,
                          g_pMenuQuadBatchEntries[index].vertices[2],
                          g_pMenuQuadBatchEntries[index].vertices[3],
                          g_pMenuQuadBatchEntries[index].vertices[0],
                          0);
        }
        g_pMenuQuadBatchVertices = 0;
        g_dwMenuQuadBatchVertexCount = 0;
        g_dwMenuQuadBatchQuadCount = 0;
    }
    for (index = 0; index < MENU_QUAD_BATCH_CAPACITY; index++) {
        g_pMenuQuadBatchEntries[index].pixels = 0;
    }
}
