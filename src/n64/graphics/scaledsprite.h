#ifndef XG1_N64_SCALEDSPRITE_H
#define XG1_N64_SCALEDSPRITE_H

/**
 * @file
 * Layouts of sprite atlas frames and tiles, and the constants of scaled tiled sprite drawing.
 */

#include "n64/frontend/menuquad.h"
#include "n64/graphics/sprite.h"

/** Complete 24-byte sprite atlas record; the final word's purpose remains unresolved. */
struct SpriteFrame {
    s16 leftBound;       /*!< Leftmost coordinate of the frame's logical bounds. */
    s16 rightBound;      /*!< Rightmost coordinate of the frame's logical bounds. */
    s16 topBound;        /*!< Top coordinate of the frame's logical bounds. */
    s16 bottomBound;     /*!< Bottom coordinate of the frame's logical bounds. */
    u16 tileCount;       /*!< Number of tile headers in this frame. */
    u16 bitsPerPixel;    /*!< Indexed or RGBA pixel depth. */
    u32 paletteOffset;   /*!< Palette header offset from the resource base. */
    u32 tilesOffset;     /*!< First tile header offset from the resource base. */
    u8 unrecovered14[4]; /*!< Unresolved final word; zero in sampled assets is not proof of padding.
                          */
};
/** One indexed image tile header followed by pixels. */
typedef struct SpriteTile {
    u16 width;  /*!< Tile width in pixels. */
    u16 height; /*!< Tile height in pixels. */
    s16 x;      /*!< Horizontal placement relative to the frame. */
    s16 y;      /*!< Vertical placement relative to the frame. */
} SpriteTile;

/** Sprite pixel formats and texture coordinate constants. */
enum {
    SPRITE_INDEXED_4 = 4,               /*!< Four-bit indexed pixels. */
    SPRITE_INDEXED_8 = 8,               /*!< Eight-bit indexed pixels. */
    SPRITE_RGBA_16 = 16,                /*!< Sixteen-bit direct color pixels. */
    SPRITE_FIXED_TO_QUARTER_SHIFT = 14, /*!< Shift from 16.16 units to quarter units. */
    SPRITE_FIXED_QUARTER_ROUND = (1 << SPRITE_FIXED_TO_QUARTER_SHIFT) - 1, /*!< Rounding mask. */
    SPRITE_TEXTURE_RECIPROCAL = 1 << 26, /*!< Numerator for fixed texture reciprocals. */
    SPRITE_TEXTURE_CLIP_SHIFT = 7,       /*!< Clipping step shift for scaled texture coordinates. */
    SPRITE_PALETTE_HEADER_BYTES = 8      /*!< Bytes before palette entries. */
};

/**
 * Return the larger of two sprite-layout values.
 *
 * @param a The first value, evaluated twice when it is the larger.
 * @param b The second value, evaluated twice when it is the larger or equal.
 */
#define SPRITE_MAX(a, b) ((a) > (b) ? (a) : (b))
/**
 * Return the smaller of two sprite-layout values.
 *
 * @param a The first value, evaluated twice when it is the smaller.
 * @param b The second value, evaluated twice when it is the smaller or equal.
 */
#define SPRITE_MIN(a, b) ((a) < (b) ? (a) : (b))
#endif
