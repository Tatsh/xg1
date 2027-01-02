#ifndef XG1_HUDVERTEX_H
#define XG1_HUDVERTEX_H

/**
 * @file
 * A 16-byte vertex for interface sprites and the routine that fills its position, texture
 * coordinates, and alpha.
 */

#include "ultratypes.h"

/**
 * A 16-byte interface sprite vertex. The offsets of the position, texture coordinates, and alpha
 * match the libultra Vtx_t layout.
 */
typedef struct {
    s16 x;           /*!< Screen X coordinate, at 0x0. */
    s16 y;           /*!< Screen Y coordinate, at 0x2. */
    s16 z;           /*!< Depth, at 0x4, written as zero. */
    u8 unknown06[2]; /*!< Unrecovered two bytes at 0x6, not written by SetHudSpriteVertex. */
    s16 s;           /*!< Texture S coordinate, at 0x8. */
    s16 t;           /*!< Texture T coordinate, at 0xA. */
    u8 unknown0C[3]; /*!< Unrecovered three bytes at 0xC, not written by SetHudSpriteVertex. */
    u8 alpha;        /*!< Alpha, at 0xF. */
} HudSpriteVertex;

/**
 * Set the position, texture coordinates, and alpha of an interface sprite vertex. The depth is set
 * to zero, and the bytes at 0x6 and 0xC through 0xE are not written.
 *
 * @param vertex The vertex to fill.
 * @param x The screen X coordinate, truncated to 16 bits.
 * @param y The screen Y coordinate, truncated to 16 bits.
 * @param s The texture S coordinate, truncated to 16 bits.
 * @param t The texture T coordinate, truncated to 16 bits.
 * @param alpha The alpha, truncated to 8 bits.
 * @ghidraAddress USA: 0x800beb1c
 */
void SetHudSpriteVertex(HudSpriteVertex *vertex, s32 x, s32 y, s32 s, s32 t, u32 alpha);

#endif
