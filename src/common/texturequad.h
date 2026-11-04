#ifndef XG1_TEXTUREQUAD_H
#define XG1_TEXTUREQUAD_H

#include "ultratypes.h"

typedef struct {
    u16 width;
    u16 height;
    u8 *data;
    u32 pixelOffset;
    u32 paletteOffset;
} Ci8Texture;

/** @ghidraAddress USA: 0x800b9c80 */
void DrawPalettedTextureOrientedQuad(Ci8Texture *texture,
                                     s32 x,
                                     s32 y,
                                     f32 angle,
                                     s32 offsetX,
                                     s32 offsetY,
                                     s32 targetX,
                                     s32 targetY);

/** @ghidraAddress USA: 0x800b9d5c */
void DrawCi8TextureOrientedQuad(Ci8Texture *texture,
                                s32 x,
                                s32 y,
                                f32 angle,
                                s32 offsetX,
                                s32 offsetY,
                                s32 targetX,
                                s32 targetY);

#endif
