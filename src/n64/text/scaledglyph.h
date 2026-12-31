#ifndef XG1_N64_SCALEDGLYPH_H
#define XG1_N64_SCALEDGLYPH_H

#include "n64/frontend/menuquad.h"
#include "n64/text/font.h"

enum {
    FONT_GLYPH_FIXED_SHIFT = 16,
    FONT_GLYPH_TEXTURE_RECIPROCAL = 1 << 26,
    FONT_GLYPH_TEXTURE_CLIP_SHIFT = 7,
    FONT_GLYPH_QUARTER_TEXEL = 8,
    FONT_GLYPH_CULL_X_MARGIN = 320,
    FONT_GLYPH_CULL_X_SPAN = 960,
    FONT_GLYPH_CULL_Y_MINIMUM = -240,
    FONT_GLYPH_CULL_Y_MAXIMUM = 480,
    FONT_GLYPH_PALETTE_SHIFT = 28,
    FONT_GLYPH_TEXTURE_ALIGNMENT = 16,
    FONT_GLYPH_TEXTURE_ALIGNMENT_MASK = 0xfff0,
    FONT_GLYPH_QUAD_TEXTURE_ALIGNMENT_MASK = 0x1f0,
    FONT_GLYPH_INDEXED_BITS = 4,
    FONT_GLYPH_SHADOW_ALPHA = 128,
    FONT_GLYPH_CHANNEL_MASK = 255
};

#define FONT_GLYPH_SECONDARY_UNSET 0x00ff00ffU
#define FONT_GLYPH_SHADOW_COLOR 0x80000000U
#define FONT_GLYPH_MAX(a, b) ((a) > (b) ? (a) : (b))
#define FONT_GLYPH_MIN(a, b) ((a) < (b) ? (a) : (b))
#define FONT_GLYPH_QUARTER(value) ((value) << G_TEXTURE_IMAGE_FRAC)
#define FONT_GLYPH_CLAMP_QUARTER(value) FONT_GLYPH_MAX((s16)FONT_GLYPH_QUARTER(value), 0)
#define FONT_GLYPH_CLIPPED_TEXTURE(value, step)                                                    \
    ((s16)(step) < 0 ?                                                                             \
         FONT_GLYPH_MAX(                                                                           \
             ((s16)FONT_GLYPH_QUARTER(value) * (s16)(step)) >> FONT_GLYPH_TEXTURE_CLIP_SHIFT, 0) : \
         FONT_GLYPH_MIN(                                                                           \
             ((s16)FONT_GLYPH_QUARTER(value) * (s16)(step)) >> FONT_GLYPH_TEXTURE_CLIP_SHIFT, 0))

#endif
