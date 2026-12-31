#include "n64/frontend/menuquad.h"

void SetMenuQuadTexture(Gfx **displayList,
                        const void *pixels,
                        s32 bitsPerPixel,
                        s32 intensityOnly,
                        u16 width,
                        u16 height,
                        u16 paletteIndex) {
    u32 index;

    (void)displayList;
    if (g_dwMenuQuadBatchNeedsInitialization) {
        for (index = 0; index < MENU_QUAD_BATCH_CAPACITY; index++) {
            g_pMenuQuadBatchEntries[index].pixels = 0;
        }
        g_dwMenuQuadBatchNeedsInitialization = 0;
    }
    g_pMenuQuadBatchEntries[g_dwMenuQuadBatchQuadCount].pixels = pixels;
    g_pMenuQuadBatchEntries[g_dwMenuQuadBatchQuadCount].bitsPerPixel = bitsPerPixel;
    g_pMenuQuadBatchEntries[g_dwMenuQuadBatchQuadCount].intensityOnly = intensityOnly;
    g_pMenuQuadBatchEntries[g_dwMenuQuadBatchQuadCount].width = width;
    g_pMenuQuadBatchEntries[g_dwMenuQuadBatchQuadCount].height = height;
    g_pMenuQuadBatchEntries[g_dwMenuQuadBatchQuadCount].paletteIndex = paletteIndex;
}
