#include "n64/drafts/fontlookup.h"
#include "n64/drafts/styledtext.h"

void AppendWideTextToLayout(Gfx **displayList, PreparedFontGlyph *glyphs, const u16 *text) {
    u16 *cursor = (u16 *)text;
    FontGlyphCandidate *glyph;
    FontGlyphCandidate *companion;
    s32 scaleFixed16;
    s32 nextY;
    u16 character;
    u16 count;

    while ((character = *cursor) != 0) {
        if (character == '\n' || character == '\r') {
            WrapPreparedTextLine(displayList, glyphs);
            RenderPreparedTextLine(displayList, glyphs, *cursor != '\n');
            g_nFontCursorX = (u16)g_nFontRegionX;
            nextY = g_nFontCursorY + g_nFontLineSpacing;
            if (nextY < STYLED_TEXT_CURSOR_Y_LIMIT + 1) {
                g_nFontCursorY = nextY;
            } else {
                g_nFontCursorY = STYLED_TEXT_CURSOR_Y_LIMIT;
            }
        } else {
            glyph = LookupFontGlyph(character, &scaleFixed16, &companion);
            if (glyph == 0) {
                WrapPreparedTextLine(displayList, glyphs);
            }
            count = g_wPreparedFontGlyphCount;
            glyphs[count].glyph = glyph;
            glyphs[count].secondGlyph = companion;
            glyphs[count].scaleFixed16 = scaleFixed16;
            glyphs[count].color = g_dwFontPrimaryColor;
            g_wPreparedFontGlyphCount = count + 1;
        }
        cursor++;
    }
    WrapPreparedTextLine(displayList, glyphs);
}
