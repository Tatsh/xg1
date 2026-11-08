#include "n64/drafts/styledtext.h"

static __inline__ s32 MeasurePreparedPrefix(PreparedFontGlyph *glyphs, s16 count) {
    s32 index;
    s32 width = 0;

    for (index = 0; index < count; index++) {
        if (glyphs[index].glyph) {
            width += (glyphs[index].glyph->width * glyphs[index].scaleFixed16) >>
                     STYLED_TEXT_FIXED_SHIFT;
        } else {
            width += STYLED_TEXT_MISSING_ADVANCE +
                     g_nFontPixelHeight / STYLED_TEXT_MISSING_HEIGHT_DIVISOR;
        }
        if (index < count - 1) {
            width += g_nFontCharacterSpacing;
        }
    }
    return width;
}

void WrapPreparedTextLine(Gfx **displayList, PreparedFontGlyph *glyphs) {
    s32 split;
    s32 originalCount;

    if (!(g_bFontLayoutFlags & FONT_LAYOUT_WRAP)) {
        return;
    }
    while (MeasurePreparedPrefix(glyphs, g_wPreparedFontGlyphCount) > g_nFontRegionWidth) {
        split = g_wPreparedFontGlyphCount - 1;
        while (split >= 0 && glyphs[split].glyph) {
            split--;
        }
        if (split >= 0) {
            if (MeasurePreparedPrefix(glyphs, split) < g_nFontRegionWidth / 2) {
                split = g_wPreparedFontGlyphCount - 1;
                while (split > 0 && MeasurePreparedPrefix(glyphs, split) > g_nFontRegionWidth) {
                    split--;
                }
                originalCount = g_wPreparedFontGlyphCount;
                g_wPreparedFontGlyphCount = split;
            } else {
                originalCount = g_wPreparedFontGlyphCount;
                g_wPreparedFontGlyphCount = split;
                split++;
            }
        } else {
            split = g_wPreparedFontGlyphCount - 1;
            while (split > 0 && MeasurePreparedPrefix(glyphs, split) > g_nFontRegionWidth) {
                split--;
            }
            originalCount = g_wPreparedFontGlyphCount;
            g_wPreparedFontGlyphCount = split;
        }
        RenderPreparedTextLine(displayList, glyphs, 1);
        g_nFontCursorX = (u16)g_nFontRegionX;
        if (g_nFontCursorY + g_nFontLineSpacing > STYLED_TEXT_CURSOR_Y_LIMIT) {
            g_nFontCursorY = STYLED_TEXT_CURSOR_Y_LIMIT;
        } else {
            g_nFontCursorY += g_nFontLineSpacing;
        }
        for (; split < originalCount; split++) {
            glyphs[g_wPreparedFontGlyphCount++] = glyphs[split];
        }
    }
}
