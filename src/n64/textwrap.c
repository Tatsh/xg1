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

void RenderPreparedTextLine(Gfx **displayList, PreparedFontGlyph *glyphs, s32 justify) {
    s32 index;
    s32 width;
    s32 spaces;
    s32 wordExtra;
    s32 characterExtra;
    s32 advance;
    PreparedFontGlyph *glyph;

    width = MeasurePreparedPrefix(glyphs, g_wPreparedFontGlyphCount);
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
            if (glyphs[index].glyph) {
                if (g_nFontBatchingEnabled && QueueDeferredFontGlyph(glyphs[index].glyph,
                                                                     glyphs[index].scaleFixed16,
                                                                     g_nFontCursorX,
                                                                     g_nFontCursorY,
                                                                     glyphs[index].color)) {
                    if (glyphs[index].secondGlyph &&
                        !QueueDeferredFontGlyph(glyphs[index].secondGlyph,
                                                glyphs[index].scaleFixed16,
                                                g_nFontCursorX,
                                                g_nFontCursorY,
                                                glyphs[index].color)) {
                        DrawScaledFontGlyph(displayList,
                                            glyphs[index].secondGlyph,
                                            glyphs[index].scaleFixed16,
                                            g_nFontCursorX,
                                            g_nFontCursorY,
                                            glyphs[index].color);
                    }
                    g_nFontCursorX += (glyphs[index].glyph->width * glyphs[index].scaleFixed16) >>
                                      STYLED_TEXT_FIXED_SHIFT;
                } else {
                    advance = DrawScaledFontGlyph(displayList,
                                                  glyphs[index].glyph,
                                                  glyphs[index].scaleFixed16,
                                                  g_nFontCursorX,
                                                  g_nFontCursorY,
                                                  glyphs[index].color);
                    if (glyphs[index].secondGlyph) {
                        DrawScaledFontGlyph(displayList,
                                            glyphs[index].secondGlyph,
                                            glyphs[index].scaleFixed16,
                                            g_nFontCursorX,
                                            g_nFontCursorY,
                                            glyphs[index].color);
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
                g_nFontCursorX += STYLED_TEXT_MISSING_ADVANCE +
                                  g_nFontPixelHeight / STYLED_TEXT_MISSING_HEIGHT_DIVISOR +
                                  wordExtra;
            }
            g_nFontCursorX += g_nFontCharacterSpacing;
        }
        g_nFontCursorX = (u16)g_nFontRegionX + (u16)g_nFontRegionWidth;
    }
    g_wPreparedFontGlyphCount = 0;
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
