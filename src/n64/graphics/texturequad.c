#include "n64/graphics/texturequad.h"

#include "n64/runtime/graphicsmemory.h"

#ifndef XG1_PALETTED_TEXTURE_ORIENTED_QUAD_DEFINITION
#define XG1_PALETTED_TEXTURE_ORIENTED_QUAD_DEFINITION
#endif

XG1_PALETTED_TEXTURE_ORIENTED_QUAD_DEFINITION void
DrawPalettedTextureOrientedQuad(Ci8Texture *texture,
                                s32 x,
                                s32 y,
                                f32 angle,
                                s32 offsetX,
                                s32 offsetY,
                                s32 targetX,
                                s32 targetY) {
    gDPLoadTLUT_pal256(g_pGraphicsCommandWriteCursor++,
                       (unsigned long)texture->data + texture->paletteOffset);
    DrawCi8TextureOrientedQuad(texture, x, y, angle, offsetX, offsetY, targetX, targetY);
}
