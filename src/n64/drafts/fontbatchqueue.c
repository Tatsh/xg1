#include "n64/font.h"

s32 QueueDeferredFontGlyph(FontGlyphCandidate *glyph, u32 scaleFixed16, s16 x, s16 y, u32 color) {
    u32 index;
    FontGlyphGroup *group;

    if ((u16)(x + FONT_BATCH_CULL_WIDTH) > 3 * FONT_BATCH_CULL_WIDTH ||
        y < -FONT_BATCH_CULL_HEIGHT || y > 2 * FONT_BATCH_CULL_HEIGHT) {
        return 1;
    }
    if (g_wNextQueuedTextGlyphIndex >= FONT_BATCH_GLYPH_CAPACITY) {
        return 0;
    }
    if (g_nLastQueuedGlyphColorIndex < 0 || color != g_dwLastQueuedGlyphColor) {
        for (index = 0; index < g_wQueuedTextGlyphColorCount; index++) {
            if (g_adQueuedTextGlyphColors[index] == color) {
                break;
            }
        }
        if (index >= g_wQueuedTextGlyphColorCount) {
            if (index >= FONT_BATCH_COLOR_CAPACITY) {
                return 0;
            }
            g_adQueuedTextGlyphColors[index] = color;
            g_wQueuedTextGlyphColorCount++;
        }
        g_nLastQueuedGlyphColorIndex = index;
        g_dwLastQueuedGlyphColor = color;
    }
    for (index = 0; index < g_wQueuedTextGlyphGroupCount; index++) {
        if (g_pQueuedTextGlyphGroups[index].glyph == glyph &&
            g_pQueuedTextGlyphGroups[index].scaleFixed16 == scaleFixed16) {
            break;
        }
    }
    if (index >= g_wQueuedTextGlyphGroupCount) {
        if (index >= FONT_BATCH_GROUP_CAPACITY) {
            return 0;
        }
        g_pQueuedTextGlyphGroups[index].firstGlyphIndex = FONT_BATCH_LIST_END;
        g_pQueuedTextGlyphGroups[index].scaleFixed16 = scaleFixed16;
        g_pQueuedTextGlyphGroups[index].glyph = glyph;
        g_wQueuedTextGlyphGroupCount++;
    }
    group = &g_pQueuedTextGlyphGroups[index];
    g_pQueuedTextGlyphRecords[g_wNextQueuedTextGlyphIndex].nextAndColorIndex =
        (g_pQueuedTextGlyphRecords[g_wNextQueuedTextGlyphIndex].nextAndColorIndex &
         FONT_BATCH_COLOR_MASK) |
        (group->firstGlyphIndex << FONT_BATCH_LINK_SHIFT);
    g_pQueuedTextGlyphRecords[g_wNextQueuedTextGlyphIndex].x = x;
    g_pQueuedTextGlyphRecords[g_wNextQueuedTextGlyphIndex].y = y;
    g_pQueuedTextGlyphRecords[g_wNextQueuedTextGlyphIndex].nextAndColorIndex =
        (g_pQueuedTextGlyphRecords[g_wNextQueuedTextGlyphIndex].nextAndColorIndex &
         FONT_BATCH_LINK_MASK) |
        (g_nLastQueuedGlyphColorIndex & FONT_BATCH_COLOR_MASK);
    group->firstGlyphIndex = g_wNextQueuedTextGlyphIndex;
    g_wNextQueuedTextGlyphIndex++;
    return 1;
}
