#ifndef XG1_SCALEDSPRITE_DRAFT_H
#define XG1_SCALEDSPRITE_DRAFT_H
#include "menuquad.h"
#include "sprite.h"

/* shortcut: bounds and trailing bytes remain unresolved; recover before exact-source acceptance. */
struct SpriteFrame {
    u16 unrecoveredBounds[4]; /* +0x00 */
    u16 tileCount;
    u16 bitsPerPixel;
    u32 paletteOffset;
    u32 tilesOffset;
    u8 unrecovered14[4]; /* +0x14; zero in sampled assets does not establish padding */
};
typedef struct SpriteTile {
    u16 width;
    u16 height;
    s16 x;
    s16 y;
} SpriteTile;

enum {
    SPRITE_INDEXED_4 = 4,
    SPRITE_INDEXED_8 = 8,
    SPRITE_RGBA_16 = 16,
    SPRITE_FIXED_TO_QUARTER_SHIFT = 14,
    SPRITE_FIXED_QUARTER_ROUND = (1 << SPRITE_FIXED_TO_QUARTER_SHIFT) - 1,
    SPRITE_TEXTURE_RECIPROCAL = 1 << 26,
    SPRITE_TEXTURE_CLIP_SHIFT = 7,
    SPRITE_PALETTE_HEADER_BYTES = 8
};

#define SPRITE_MAX(a, b) ((a) > (b) ? (a) : (b))
#define SPRITE_MIN(a, b) ((a) < (b) ? (a) : (b))
#endif
