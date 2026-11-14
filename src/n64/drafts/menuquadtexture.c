#include "n64/menuquad.h"

void SetMenuQuadTexture(Gfx **displayList,
                        const void *pixels,
                        s32 bitsPerPixel,
                        s32 intensityOnly,
                        u16 width,
                        u16 height,
                        u16 paletteIndex) {
    volatile u32 *quadCount;
    MenuQuadBatchEntry *volatile *entries;
    MenuQuadBatchEntry *entry;
    u32 index;

    (void)displayList;
    if (g_dwMenuQuadBatchNeedsInitialization) {
        entries = &g_pMenuQuadBatchEntries;
        for (index = 0; index < MENU_QUAD_BATCH_CAPACITY; index++) {
            (*entries)[index].pixels = 0;
        }
        g_dwMenuQuadBatchNeedsInitialization = 0;
    }
    quadCount = &g_dwMenuQuadBatchQuadCount;
    entries = &g_pMenuQuadBatchEntries;
    entry = &(*entries)[*quadCount];
    entry->pixels = pixels;
    entry->bitsPerPixel = bitsPerPixel;
    (*entries)[*quadCount].intensityOnly = intensityOnly;
    entry = &(*entries)[*quadCount];
    entry->width = width;
    entry->height = height;
    entry->paletteIndex = paletteIndex;
}
