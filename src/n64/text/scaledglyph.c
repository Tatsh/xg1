#include "n64/text/scaledglyph.h"

u16 DrawScaledFontGlyph(
    Gfx **displayList, FontGlyphCandidate *glyph, u32 scaleFixed16, s16 x, s16 y, u32 color) {
    u16 width;
    u16 height;
    u16 baseline;
    u32 step;
    u8 palette;

    width = (glyph->width * scaleFixed16) >> FONT_GLYPH_FIXED_SHIFT;
    height = (glyph->height * scaleFixed16) >> FONT_GLYPH_FIXED_SHIFT;
    baseline = (glyph->baselineOffset * scaleFixed16) >> FONT_GLYPH_FIXED_SHIFT;
    step = FONT_GLYPH_TEXTURE_RECIPROCAL / scaleFixed16;
    palette = color >> FONT_GLYPH_PALETTE_SHIFT;

    if ((u16)(x + FONT_GLYPH_CULL_X_MARGIN) > FONT_GLYPH_CULL_X_SPAN ||
        y < FONT_GLYPH_CULL_Y_MINIMUM || y > FONT_GLYPH_CULL_Y_MAXIMUM) {
        return width;
    }
    if (g_nFontQuadRenderingEnabled) {
        u32 top = color | FONT_OPAQUE_ALPHA;
        u32 bottom;
        if (g_dwFontSecondaryColor != FONT_GLYPH_SECONDARY_UNSET) {
            bottom = g_dwFontSecondaryColor | FONT_OPAQUE_ALPHA;
        } else {
            bottom = top;
        }
        if (g_pCachedFontGlyph != glyph || g_nCachedFontGlyphPalette != palette) {
            SetMenuQuadTexture(displayList,
                               glyph->pixels,
                               FONT_GLYPH_INDEXED_BITS,
                               0,
                               (glyph->width + FONT_GLYPH_TEXTURE_ALIGNMENT - 1) &
                                   FONT_GLYPH_QUAD_TEXTURE_ALIGNMENT_MASK,
                               glyph->height,
                               palette);
            g_pCachedFontGlyph = glyph;
            g_nCachedFontGlyphPalette = palette;
        }
        if (g_nFontDropShadowEnabled) {
            QueueMenuTexturedQuadXY(displayList,
                                    (s16)(x + g_nFontShadowOffset),
                                    (s16)(y - baseline + g_nFontShadowOffset),
                                    (s16)width,
                                    (s16)height,
                                    (s16)g_nFontQuadVertexDepth,
                                    glyph->width,
                                    glyph->height,
                                    FONT_GLYPH_SHADOW_COLOR,
                                    FONT_GLYPH_SHADOW_COLOR,
                                    FONT_GLYPH_SHADOW_COLOR,
                                    FONT_GLYPH_SHADOW_COLOR);
            FlushMenuQuadBatch(displayList);
        }
        QueueMenuTexturedQuadXY(displayList,
                                x,
                                (s16)(y - baseline),
                                (s16)width,
                                (s16)height,
                                (s16)g_nFontQuadVertexDepth,
                                glyph->width,
                                glyph->height,
                                top,
                                top,
                                bottom,
                                bottom);
        if (g_nFontDropShadowEnabled) {
            FlushMenuQuadBatch(displayList);
        }
    } else {
        if (g_pCachedFontGlyph != glyph || g_nCachedFontGlyphPalette != palette) {
            gDPLoadTextureBlock_4b((*displayList)++,
                                   glyph->pixels,
                                   G_IM_FMT_CI,
                                   (glyph->width + FONT_GLYPH_TEXTURE_ALIGNMENT - 1) &
                                       FONT_GLYPH_TEXTURE_ALIGNMENT_MASK,
                                   glyph->height,
                                   palette,
                                   G_TX_CLAMP,
                                   G_TX_CLAMP,
                                   G_TX_NOMASK,
                                   G_TX_NOMASK,
                                   G_TX_NOLOD,
                                   G_TX_NOLOD);
            g_pCachedFontGlyph = glyph;
            g_nCachedFontGlyphPalette = palette;
        }
        if (g_nFontDropShadowEnabled) {
            gDPSetPrimColor((*displayList)++, 0, 0, 0, 0, 0, FONT_GLYPH_SHADOW_ALPHA);
            /* Shadow right and bottom edges stay at the unshifted glyph boundary. */
            gSPTextureRectangle(
                (*displayList)++,
                FONT_GLYPH_CLAMP_QUARTER(x + g_nFontShadowOffset),
                FONT_GLYPH_CLAMP_QUARTER(y - baseline + g_nFontShadowOffset),
                FONT_GLYPH_CLAMP_QUARTER(x + width - 1),
                FONT_GLYPH_CLAMP_QUARTER(y - baseline + height - 1),
                G_TX_RENDERTILE,
                (s16)FONT_GLYPH_QUARTER(x + g_nFontShadowOffset) < 0 ?
                    FONT_GLYPH_QUARTER_TEXEL -
                        FONT_GLYPH_CLIPPED_TEXTURE(x + g_nFontShadowOffset, step) :
                    FONT_GLYPH_QUARTER_TEXEL,
                FONT_GLYPH_QUARTER((s16)y - (s16)baseline + g_nFontShadowOffset) < 0 ?
                    -FONT_GLYPH_CLIPPED_TEXTURE(y - baseline + g_nFontShadowOffset, step) :
                    0,
                step,
                step);
            gDPSetPrimColor((*displayList)++,
                            0,
                            0,
                            color & FONT_GLYPH_CHANNEL_MASK,
                            (color >> 8) & FONT_GLYPH_CHANNEL_MASK,
                            (color >> 16) & FONT_GLYPH_CHANNEL_MASK,
                            FONT_GLYPH_CHANNEL_MASK);
        } else if (g_dwCachedImmediateFontColor != color) {
            gDPSetPrimColor((*displayList)++,
                            0,
                            0,
                            color & FONT_GLYPH_CHANNEL_MASK,
                            (color >> 8) & FONT_GLYPH_CHANNEL_MASK,
                            (color >> 16) & FONT_GLYPH_CHANNEL_MASK,
                            FONT_GLYPH_CHANNEL_MASK);
            g_dwCachedImmediateFontColor = color;
        }
        gSPTextureRectangle((*displayList)++,
                            FONT_GLYPH_CLAMP_QUARTER(x),
                            FONT_GLYPH_CLAMP_QUARTER(y - baseline),
                            FONT_GLYPH_CLAMP_QUARTER(x + width - 1),
                            FONT_GLYPH_CLAMP_QUARTER(y - baseline + height - 1),
                            G_TX_RENDERTILE,
                            (s16)FONT_GLYPH_QUARTER(x) < 0 ?
                                FONT_GLYPH_QUARTER_TEXEL - FONT_GLYPH_CLIPPED_TEXTURE(x, step) :
                                FONT_GLYPH_QUARTER_TEXEL,
                            FONT_GLYPH_QUARTER((s16)y - (s16)baseline) < 0 ?
                                -FONT_GLYPH_CLIPPED_TEXTURE(y - baseline, step) :
                                0,
                            step,
                            step);
    }
    return width;
}
