#include "n64/drafts/styledtext.h"

void RenderPreparedTextLine(Gfx **displayList, PreparedFontGlyph *glyphs, s32 justify) {
    s32 index;
    s32 measureIndex;
    s32 width = 0;
    s32 spaces;
    s32 wordExtra;
    s32 characterExtra;
    u16 advance;
    PreparedFontGlyph *glyph;

    for (measureIndex = 0; measureIndex < (s16)g_wPreparedFontGlyphCount; measureIndex++) {
        if (glyphs[measureIndex].glyph) {
            width += (glyphs[measureIndex].glyph->width * glyphs[measureIndex].scaleFixed16) >>
                     STYLED_TEXT_FIXED_SHIFT;
        } else {
            width += STYLED_TEXT_MISSING_ADVANCE +
                     g_nFontPixelHeight / STYLED_TEXT_MISSING_HEIGHT_DIVISOR;
        }
        if (measureIndex < (s16)g_wPreparedFontGlyphCount - 1) {
            width += g_nFontCharacterSpacing;
        }
    }
    if (g_wPreparedFontGlyphCount == 0) {
        return;
    }
    if (g_nFontCursorY >= g_nFontRegionY + g_nFontRegionHeight ||
        g_nFontCursorY >= STYLED_TEXT_CURSOR_Y_LIMIT) {
        g_wPreparedFontGlyphCount = 0;
        return;
    }
    if (!justify || (g_bFontLayoutFlags & FONT_ALIGNMENT_MASK) != FONT_ALIGN_JUSTIFIED) {
        if ((g_bFontLayoutFlags & FONT_ALIGNMENT_MASK) == FONT_ALIGN_RIGHT) {
            g_nFontCursorX = (u16)g_nFontRegionX + (u16)g_nFontRegionWidth - width;
        } else if ((g_bFontLayoutFlags & FONT_ALIGNMENT_MASK) == FONT_ALIGN_CENTER) {
            g_nFontCursorX = (u16)g_nFontRegionX + (g_nFontRegionWidth - width) / 2;
        }
        for (index = 0; index < g_wPreparedFontGlyphCount; index++) {
            glyph = &glyphs[index];
            if (glyph->glyph) {
                if (g_nFontBatchingEnabled && QueueDeferredFontGlyph(glyph->glyph,
                                                                     glyph->scaleFixed16,
                                                                     g_nFontCursorX,
                                                                     g_nFontCursorY,
                                                                     glyph->color)) {
                    if (glyph->secondGlyph && !QueueDeferredFontGlyph(glyph->secondGlyph,
                                                                      glyph->scaleFixed16,
                                                                      g_nFontCursorX,
                                                                      g_nFontCursorY,
                                                                      glyph->color)) {
                        DrawScaledFontGlyph(displayList,
                                            glyph->secondGlyph,
                                            glyph->scaleFixed16,
                                            g_nFontCursorX,
                                            g_nFontCursorY,
                                            glyph->color);
                    }
                    g_nFontCursorX +=
                        (glyph->glyph->width * glyph->scaleFixed16) >> STYLED_TEXT_FIXED_SHIFT;
                } else {
                    advance = DrawScaledFontGlyph(displayList,
                                                  glyph->glyph,
                                                  glyph->scaleFixed16,
                                                  g_nFontCursorX,
                                                  g_nFontCursorY,
                                                  glyph->color);
                    if (glyph->secondGlyph) {
                        DrawScaledFontGlyph(displayList,
                                            glyph->secondGlyph,
                                            glyph->scaleFixed16,
                                            g_nFontCursorX,
                                            g_nFontCursorY,
                                            glyph->color);
                    }
                    g_nFontCursorX += advance;
                }
            } else {
                g_nFontCursorX += STYLED_TEXT_MISSING_ADVANCE +
                                  g_nFontPixelHeight / STYLED_TEXT_MISSING_HEIGHT_DIVISOR;
            }
            g_nFontCursorX += g_nFontCharacterSpacing;
        }
        if (g_bFontLayoutFlags & FONT_ALIGN_RIGHT) {
            g_nFontCursorX = (u16)g_nFontRegionX + (u16)g_nFontRegionWidth;
        }
    } else {
        spaces = 0;
        for (index = 0; index < g_wPreparedFontGlyphCount; index++) {
            spaces += glyphs[index].glyph == 0;
        }
        wordExtra = 0;
        if (spaces > 0) {
            wordExtra = ((g_nFontRegionWidth - width) / STYLED_TEXT_JUSTIFY_WORD_DIVISOR) / spaces;
            width += wordExtra * spaces;
        }
        for (index = 0; index < g_wPreparedFontGlyphCount; index++) {
            glyph = &glyphs[index];
            characterExtra = 0;
            if (g_wPreparedFontGlyphCount >= 2) {
                characterExtra =
                    ((g_nFontRegionWidth - width) * index) / (g_wPreparedFontGlyphCount - 1);
            }
            if (glyph->glyph) {
                if (g_nFontBatchingEnabled &&
                    QueueDeferredFontGlyph(glyph->glyph,
                                           glyph->scaleFixed16,
                                           (s16)(g_nFontCursorX + characterExtra),
                                           g_nFontCursorY,
                                           glyph->color)) {
                    if (glyph->secondGlyph &&
                        !QueueDeferredFontGlyph(glyph->secondGlyph,
                                                glyph->scaleFixed16,
                                                (s16)(g_nFontCursorX + characterExtra),
                                                g_nFontCursorY,
                                                glyph->color)) {
                        DrawScaledFontGlyph(displayList,
                                            glyph->secondGlyph,
                                            glyph->scaleFixed16,
                                            (s16)(g_nFontCursorX + characterExtra),
                                            g_nFontCursorY,
                                            glyph->color);
                    }
                    g_nFontCursorX +=
                        (glyph->glyph->width * glyph->scaleFixed16) >> STYLED_TEXT_FIXED_SHIFT;
                } else {
                    advance = DrawScaledFontGlyph(displayList,
                                                  glyph->glyph,
                                                  glyph->scaleFixed16,
                                                  (s16)(g_nFontCursorX + characterExtra),
                                                  g_nFontCursorY,
                                                  glyph->color);
                    if (glyph->secondGlyph) {
                        DrawScaledFontGlyph(displayList,
                                            glyph->secondGlyph,
                                            glyph->scaleFixed16,
                                            (s16)(g_nFontCursorX + characterExtra),
                                            g_nFontCursorY,
                                            glyph->color);
                    }
                    g_nFontCursorX += advance;
                }
            } else {
                g_nFontCursorX += wordExtra + STYLED_TEXT_MISSING_ADVANCE +
                                  g_nFontPixelHeight / STYLED_TEXT_MISSING_HEIGHT_DIVISOR;
            }
            g_nFontCursorX += g_nFontCharacterSpacing;
        }
        g_nFontCursorX = (u16)g_nFontRegionX + (u16)g_nFontRegionWidth;
    }
    g_wPreparedFontGlyphCount = 0;
}
