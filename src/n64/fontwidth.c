#include "n64/drafts/fontlookup.h"

enum {
    FONT_WIDTH_SCALE_SHIFT = 16,
    FONT_WIDTH_MISSING_HEIGHT_DIVISOR = 4,
    FONT_WIDTH_MISSING_ADVANCE = 6
};

u16 CalculateFontTextWidth(const u16 *text) {
    s32 width = 0;
    s32 scaleFixed16;
    s32 advance;
    FontGlyphCandidate *glyph;

    if (*text != 0) {
        do {
            glyph = LookupFontGlyph(*text, &scaleFixed16, 0);
            if (glyph != 0) {
                advance = (u32)(glyph->width * scaleFixed16) >> FONT_WIDTH_SCALE_SHIFT;
            } else {
                advance = g_nFontPixelHeight / FONT_WIDTH_MISSING_HEIGHT_DIVISOR +
                          FONT_WIDTH_MISSING_ADVANCE;
            }
            width += advance;
            text++;
            if (*text == 0) {
                return (u16)width;
            }
            width += g_nFontCharacterSpacing;
        } while (1);
    }
    return (u16)width;
}
