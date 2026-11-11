#include "n64/font.h"
#include "n64/menuquad.h"

void FlushFontGlyphBatch(Gfx **displayList) {
    u32 groupIndex;
    u32 recordIndex;

    if (!g_nFontBatchingEnabled) {
        return;
    }
    for (groupIndex = 0; groupIndex < g_wQueuedTextGlyphGroupCount; groupIndex++) {
        recordIndex = g_pQueuedTextGlyphGroups[groupIndex].firstGlyphIndex;
        while (recordIndex != FONT_BATCH_LIST_END) {
            DrawScaledFontGlyph(
                displayList,
                g_pQueuedTextGlyphGroups[groupIndex].glyph,
                g_pQueuedTextGlyphGroups[groupIndex].scaleFixed16,
                g_pQueuedTextGlyphRecords[recordIndex].x,
                g_pQueuedTextGlyphRecords[recordIndex].y,
                g_adQueuedTextGlyphColors[g_pQueuedTextGlyphRecords[recordIndex].nextAndColorIndex &
                                          FONT_BATCH_COLOR_MASK]);
            recordIndex =
                g_pQueuedTextGlyphRecords[recordIndex].nextAndColorIndex >> FONT_BATCH_LINK_SHIFT;
        }
    }
    FlushMenuQuadBatch(displayList);
    g_wNextQueuedTextGlyphIndex = 1;
    g_wQueuedTextGlyphColorCount = 0;
    g_wQueuedTextGlyphGroupCount = 0;
}
