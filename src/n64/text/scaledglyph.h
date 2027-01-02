#ifndef XG1_N64_SCALEDGLYPH_H
#define XG1_N64_SCALEDGLYPH_H

/**
 * @file
 * Constants and helper macros of scaled font glyph drawing.
 */

#include "n64/frontend/menuquad.h"
#include "n64/text/font.h"

/** Fixed-point scales, culling bounds, colour fields, and texture layout of glyph drawing. */
enum {
    FONT_GLYPH_FIXED_SHIFT = 16,             /*!< Fractional bits of the 16.16 glyph scale. */
    FONT_GLYPH_TEXTURE_RECIPROCAL = 1 << 26, /*!< Dividend of the 5.10 texture step per scale. */
    FONT_GLYPH_TEXTURE_CLIP_SHIFT = 7, /*!< Shift from quarter pixels times step to 10.5 texels. */
    FONT_GLYPH_QUARTER_TEXEL = 8,      /*!< Quarter texel in 10.5 texture coordinates. */
    FONT_GLYPH_CULL_X_MARGIN = 320,    /*!< Offset added to X before the unsigned span test. */
    FONT_GLYPH_CULL_X_SPAN = 960,      /*!< Largest offset X drawn; X from -320 to 640 draws. */
    FONT_GLYPH_CULL_Y_MINIMUM = -240,  /*!< Lowest Y drawn. */
    FONT_GLYPH_CULL_Y_MAXIMUM = 480,   /*!< Highest Y drawn. */
    FONT_GLYPH_PALETTE_SHIFT = 28,     /*!< Shift of the palette index in the packed colour. */
    FONT_GLYPH_TEXTURE_ALIGNMENT = 16, /*!< Texel alignment of the loaded glyph width. */
    FONT_GLYPH_TEXTURE_ALIGNMENT_MASK = 0xfff0,     /*!< Mask rounding a rectangle texture width. */
    FONT_GLYPH_QUAD_TEXTURE_ALIGNMENT_MASK = 0x1f0, /*!< Mask rounding a quad texture width. */
    FONT_GLYPH_INDEXED_BITS = 4,                    /*!< Bits per texel of glyph bitmaps. */
    FONT_GLYPH_SHADOW_ALPHA = 128, /*!< Primitive alpha of a rectangle drop shadow. */
    FONT_GLYPH_CHANNEL_MASK = 255  /*!< Mask of one colour component. */
};

/** Secondary-colour sentinel; quads then use the primary colour for the lower vertices. */
#define FONT_GLYPH_SECONDARY_UNSET 0x00ff00ffU
/** Packed vertex colour of a quad drop shadow, black with 0x80 in the high byte. */
#define FONT_GLYPH_SHADOW_COLOR 0x80000000U
/** Larger of two values; each argument may be evaluated twice.
 * @param a First value.
 * @param b Second value.
 */
#define FONT_GLYPH_MAX(a, b) ((a) > (b) ? (a) : (b))
/** Smaller of two values; each argument may be evaluated twice.
 * @param a First value.
 * @param b Second value.
 */
#define FONT_GLYPH_MIN(a, b) ((a) < (b) ? (a) : (b))
/** Convert whole pixels to the 10.2 screen coordinates of a texture rectangle.
 * @param value Coordinate in pixels.
 */
#define FONT_GLYPH_QUARTER(value) ((value) << G_TEXTURE_IMAGE_FRAC)
/** Convert whole pixels to 10.2 coordinates truncated to signed 16 bits and clamped at zero.
 * @param value Coordinate in pixels.
 */
#define FONT_GLYPH_CLAMP_QUARTER(value) FONT_GLYPH_MAX((s16)FONT_GLYPH_QUARTER(value), 0)
/** Texture offset in 10.5 texels of the part of a rectangle clipped by a negative coordinate.
 * A negative step selects the larger of the product and zero, and other steps the smaller.
 * @param value Screen coordinate in pixels.
 * @param step Texture step in 5.10 format.
 */
#define FONT_GLYPH_CLIPPED_TEXTURE(value, step)                                                    \
    ((s16)(step) < 0 ?                                                                             \
         FONT_GLYPH_MAX(                                                                           \
             ((s16)FONT_GLYPH_QUARTER(value) * (s16)(step)) >> FONT_GLYPH_TEXTURE_CLIP_SHIFT, 0) : \
         FONT_GLYPH_MIN(                                                                           \
             ((s16)FONT_GLYPH_QUARTER(value) * (s16)(step)) >> FONT_GLYPH_TEXTURE_CLIP_SHIFT, 0))

#endif
