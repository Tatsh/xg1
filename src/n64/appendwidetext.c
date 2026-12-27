#include "n64/drafts/fontlookup.h"
#include "n64/drafts/styledtext.h"

void AppendWideTextToLayout(Gfx **displayList, PreparedFontGlyph *glyphs, const u16 *text) {
    u16 *cursor = (u16 *)text;
    FontGlyphCandidate *glyph;
    FontGlyphCandidate *companion;
    s32 scaleFixed16;
    u16 character;

    while ((character = *cursor) != 0) {
        if (character == '\n' || character == '\r') {
            WrapPreparedTextLine(displayList, glyphs);
            RenderPreparedTextLine(displayList, glyphs, *cursor != '\n');
            g_nFontCursorX = (u16)g_nFontRegionX;
            if (g_nFontCursorY + g_nFontLineSpacing > STYLED_TEXT_CURSOR_Y_LIMIT) {
                g_nFontCursorY = STYLED_TEXT_CURSOR_Y_LIMIT;
            } else {
                g_nFontCursorY += g_nFontLineSpacing;
            }
        } else {
            glyph = LookupFontGlyph(character, &scaleFixed16, &companion);
            if (glyph == 0) {
                WrapPreparedTextLine(displayList, glyphs);
            }
            glyphs[g_wPreparedFontGlyphCount].glyph = glyph;
            glyphs[g_wPreparedFontGlyphCount].secondGlyph = companion;
            glyphs[g_wPreparedFontGlyphCount].scaleFixed16 = scaleFixed16;
            glyphs[g_wPreparedFontGlyphCount].color = g_dwFontPrimaryColor;
            g_wPreparedFontGlyphCount++;
        }
        cursor++;
    }
    WrapPreparedTextLine(displayList, glyphs);
}
