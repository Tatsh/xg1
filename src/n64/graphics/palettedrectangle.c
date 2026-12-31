#include "n64/graphics/texturequad.h"
#include "n64/runtime/graphicsmemory.h"

void DrawPalettedTextureRectangle(Ci8Texture *texture, s32 x, s32 y) {
    gDPLoadTLUT_pal256(g_pGraphicsCommandWriteCursor++, texture->data + texture->paletteOffset);
    gDPLoadTextureBlock(g_pGraphicsCommandWriteCursor++,
                        texture->data + texture->pixelOffset,
                        G_IM_FMT_CI,
                        G_IM_SIZ_8b,
                        texture->width,
                        texture->height,
                        0,
                        G_TX_CLAMP,
                        G_TX_CLAMP,
                        G_TX_NOMASK,
                        G_TX_NOMASK,
                        G_TX_NOLOD,
                        G_TX_NOLOD);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                        x << G_TEXTURE_IMAGE_FRAC,
                        y << G_TEXTURE_IMAGE_FRAC,
                        (x + texture->width) << G_TEXTURE_IMAGE_FRAC,
                        (y + texture->height) << G_TEXTURE_IMAGE_FRAC,
                        G_TX_RENDERTILE,
                        0,
                        0,
                        CI8_RECTANGLE_TEXEL_STEP,
                        CI8_RECTANGLE_TEXEL_STEP);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
}
