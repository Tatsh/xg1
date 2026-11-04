#include "texturequad.h"

#include "graphicsmemory.h"

void DrawPalettedTextureOrientedQuad(Ci8Texture *texture,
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
