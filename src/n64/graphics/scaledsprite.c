#include "n64/graphics/scaledsprite.h"

void RenderScaledTiledSpriteFrame(Gfx **displayList,
                                  const SpriteFrame *frames,
                                  u32 frameIndex,
                                  s16 x,
                                  s16 y,
                                  u32 scaleXFixed16,
                                  u32 scaleYFixed16,
                                  s32 intensityOnly) {
    u32 dsdx = SPRITE_TEXTURE_RECIPROCAL / scaleXFixed16;
    u32 dtdy = SPRITE_TEXTURE_RECIPROCAL / scaleYFixed16;
    const SpriteFrame *frame = &frames[frameIndex];
    SpriteTile *tile;
    const void *pixels;
    u16 *palette;
    u32 i;
    s32 screenX;
    s32 screenY;
    s32 width;
    s32 height;

    if (frame->bitsPerPixel == SPRITE_INDEXED_4) {
        if (!intensityOnly) {
            palette =
                (u16 *)((const u8 *)frames + frame->paletteOffset + SPRITE_PALETTE_HEADER_BYTES);
            if (palette != g_pCachedSpritePalette) {
                if (!g_pCachedSpritePalette) {
                    gDPPipeSync((*displayList)++);
                    gDPSetTextureLUT((*displayList)++, G_TT_RGBA16);
                }
                gDPLoadTLUT_pal16((*displayList)++, 0, palette);
                g_pCachedSpritePalette = palette;
            }
        }
        tile = (SpriteTile *)((const u8 *)frames + frame->tilesOffset);
        for (i = 0; i < frame->tileCount; i++) {
            screenX = x + ((tile->x * scaleXFixed16) >> SPRITE_FIXED_TO_QUARTER_SHIFT);
            screenY = y + ((tile->y * scaleYFixed16) >> SPRITE_FIXED_TO_QUARTER_SHIFT);
            width = (tile->width * scaleXFixed16 + SPRITE_FIXED_QUARTER_ROUND) >>
                    SPRITE_FIXED_TO_QUARTER_SHIFT;
            height = (tile->height * scaleYFixed16 + SPRITE_FIXED_QUARTER_ROUND) >>
                     SPRITE_FIXED_TO_QUARTER_SHIFT;
            pixels = tile + 1;
            if (g_nSpriteQuadBatchEnabled) {
                SetMenuQuadTexture(displayList,
                                   pixels,
                                   SPRITE_INDEXED_4,
                                   intensityOnly,
                                   tile->width,
                                   tile->height,
                                   0);
                QueueMenuTexturedQuadXY(displayList,
                                        (s16)(screenX >> G_TEXTURE_IMAGE_FRAC),
                                        (s16)(screenY >> G_TEXTURE_IMAGE_FRAC),
                                        (s16)(width >> G_TEXTURE_IMAGE_FRAC),
                                        (s16)(height >> G_TEXTURE_IMAGE_FRAC),
                                        (s16)g_nSpriteQuadVertexDepth,
                                        (s16)tile->width,
                                        (s16)tile->height,
                                        g_dwSpriteTopLeftColor,
                                        g_dwSpriteTopRightColor,
                                        g_dwSpriteBottomRightColor,
                                        g_dwSpriteBottomLeftColor);
            } else {
                if (intensityOnly) {
                    gDPLoadTextureBlock_4b((*displayList)++,
                                           pixels,
                                           G_IM_FMT_I,
                                           tile->width,
                                           tile->height,
                                           0,
                                           G_TX_CLAMP,
                                           G_TX_CLAMP,
                                           G_TX_NOMASK,
                                           G_TX_NOMASK,
                                           G_TX_NOLOD,
                                           G_TX_NOLOD);
                } else {
                    gDPLoadTextureBlock_4b((*displayList)++,
                                           pixels,
                                           G_IM_FMT_CI,
                                           tile->width,
                                           tile->height,
                                           0,
                                           G_TX_CLAMP,
                                           G_TX_CLAMP,
                                           G_TX_NOMASK,
                                           G_TX_NOMASK,
                                           G_TX_NOLOD,
                                           G_TX_NOLOD);
                }
                gSPTextureRectangle(
                    (*displayList)++,
                    SPRITE_MAX((s16)screenX, 0),
                    SPRITE_MAX((s16)screenY, 0),
                    SPRITE_MAX((s16)(screenX + width), 0),
                    SPRITE_MAX((s16)(screenY + height), 0),
                    G_TX_RENDERTILE,
                    (s16)screenX < 0 ?
                        -((s16)dsdx < 0 ?
                              SPRITE_MAX(((s16)screenX * (s16)dsdx) >> SPRITE_TEXTURE_CLIP_SHIFT,
                                         0) :
                              SPRITE_MIN(((s16)screenX * (s16)dsdx) >> SPRITE_TEXTURE_CLIP_SHIFT,
                                         0)) :
                        0,
                    screenY < 0 ?
                        -((s16)dtdy < 0 ?
                              SPRITE_MAX(((s16)screenY * (s16)dtdy) >> SPRITE_TEXTURE_CLIP_SHIFT,
                                         0) :
                              SPRITE_MIN(((s16)screenY * (s16)dtdy) >> SPRITE_TEXTURE_CLIP_SHIFT,
                                         0)) :
                        0,
                    dsdx,
                    dtdy);
            }
            tile = (SpriteTile *)((const u8 *)tile + sizeof(SpriteTile) +
                                  ((tile->width + 1) >> 1) * tile->height);
        }
    } else if (frame->bitsPerPixel == SPRITE_INDEXED_8) {
        if (!intensityOnly) {
            palette =
                (u16 *)((const u8 *)frames + frame->paletteOffset + SPRITE_PALETTE_HEADER_BYTES);
            if (palette != g_pCachedSpritePalette) {
                if (!g_pCachedSpritePalette) {
                    gDPPipeSync((*displayList)++);
                    gDPSetTextureLUT((*displayList)++, G_TT_RGBA16);
                }
                gDPLoadTLUT_pal256((*displayList)++, palette);
                g_pCachedSpritePalette = palette;
            }
        }
        tile = (SpriteTile *)((const u8 *)frames + frame->tilesOffset);
        for (i = 0; i < frame->tileCount; i++) {
            screenX = x + ((tile->x * scaleXFixed16) >> SPRITE_FIXED_TO_QUARTER_SHIFT);
            screenY = y + ((tile->y * scaleYFixed16) >> SPRITE_FIXED_TO_QUARTER_SHIFT);
            width = (tile->width * scaleXFixed16 + SPRITE_FIXED_QUARTER_ROUND) >>
                    SPRITE_FIXED_TO_QUARTER_SHIFT;
            height = (tile->height * scaleYFixed16 + SPRITE_FIXED_QUARTER_ROUND) >>
                     SPRITE_FIXED_TO_QUARTER_SHIFT;
            pixels = tile + 1;
            if (g_nSpriteQuadBatchEnabled) {
                SetMenuQuadTexture(displayList,
                                   pixels,
                                   SPRITE_INDEXED_8,
                                   intensityOnly,
                                   tile->width,
                                   tile->height,
                                   0);
                QueueMenuTexturedQuadXY(displayList,
                                        (s16)(screenX >> G_TEXTURE_IMAGE_FRAC),
                                        (s16)(screenY >> G_TEXTURE_IMAGE_FRAC),
                                        (s16)(width >> G_TEXTURE_IMAGE_FRAC),
                                        (s16)(height >> G_TEXTURE_IMAGE_FRAC),
                                        (s16)g_nSpriteQuadVertexDepth,
                                        (s16)tile->width,
                                        (s16)tile->height,
                                        g_dwSpriteTopLeftColor,
                                        g_dwSpriteTopRightColor,
                                        g_dwSpriteBottomRightColor,
                                        g_dwSpriteBottomLeftColor);
            } else {
                if (intensityOnly) {
                    gDPLoadTextureBlock((*displayList)++,
                                        pixels,
                                        G_IM_FMT_I,
                                        G_IM_SIZ_8b,
                                        tile->width,
                                        tile->height,
                                        0,
                                        G_TX_CLAMP,
                                        G_TX_CLAMP,
                                        G_TX_NOMASK,
                                        G_TX_NOMASK,
                                        G_TX_NOLOD,
                                        G_TX_NOLOD);
                } else {
                    gDPLoadTextureBlock((*displayList)++,
                                        pixels,
                                        G_IM_FMT_CI,
                                        G_IM_SIZ_8b,
                                        tile->width,
                                        tile->height,
                                        0,
                                        G_TX_CLAMP,
                                        G_TX_CLAMP,
                                        G_TX_NOMASK,
                                        G_TX_NOMASK,
                                        G_TX_NOLOD,
                                        G_TX_NOLOD);
                }
                gSPTextureRectangle(
                    (*displayList)++,
                    SPRITE_MAX((s16)screenX, 0),
                    SPRITE_MAX((s16)screenY, 0),
                    SPRITE_MAX((s16)(screenX + width), 0),
                    SPRITE_MAX((s16)(screenY + height), 0),
                    G_TX_RENDERTILE,
                    (s16)screenX < 0 ?
                        -((s16)dsdx < 0 ?
                              SPRITE_MAX(((s16)screenX * (s16)dsdx) >> SPRITE_TEXTURE_CLIP_SHIFT,
                                         0) :
                              SPRITE_MIN(((s16)screenX * (s16)dsdx) >> SPRITE_TEXTURE_CLIP_SHIFT,
                                         0)) :
                        0,
                    screenY < 0 ?
                        -((s16)dtdy < 0 ?
                              SPRITE_MAX(((s16)screenY * (s16)dtdy) >> SPRITE_TEXTURE_CLIP_SHIFT,
                                         0) :
                              SPRITE_MIN(((s16)screenY * (s16)dtdy) >> SPRITE_TEXTURE_CLIP_SHIFT,
                                         0)) :
                        0,
                    dsdx,
                    dtdy);
            }
            tile =
                (SpriteTile *)((const u8 *)tile + sizeof(SpriteTile) + tile->width * tile->height);
        }
    } else if (frame->bitsPerPixel == SPRITE_RGBA_16) {
        tile = (SpriteTile *)((const u8 *)frames + frame->tilesOffset);
        if (g_pCachedSpritePalette) {
            gDPPipeSync((*displayList)++);
            gDPSetTextureLUT((*displayList)++, G_TT_NONE);
            g_pCachedSpritePalette = 0;
        }
        for (i = 0; i < frame->tileCount; i++) {
            screenX = x + ((tile->x * scaleXFixed16) >> SPRITE_FIXED_TO_QUARTER_SHIFT);
            screenY = y + ((tile->y * scaleYFixed16) >> SPRITE_FIXED_TO_QUARTER_SHIFT);
            width = (tile->width * scaleXFixed16 + SPRITE_FIXED_QUARTER_ROUND) >>
                    SPRITE_FIXED_TO_QUARTER_SHIFT;
            height = (tile->height * scaleYFixed16 + SPRITE_FIXED_QUARTER_ROUND) >>
                     SPRITE_FIXED_TO_QUARTER_SHIFT;
            pixels = tile + 1;
            if (g_nSpriteQuadBatchEnabled) {
                SetMenuQuadTexture(displayList,
                                   pixels,
                                   SPRITE_RGBA_16,
                                   intensityOnly,
                                   tile->width,
                                   tile->height,
                                   0);
                QueueMenuTexturedQuadXY(displayList,
                                        (s16)(screenX >> G_TEXTURE_IMAGE_FRAC),
                                        (s16)(screenY >> G_TEXTURE_IMAGE_FRAC),
                                        (s16)(width >> G_TEXTURE_IMAGE_FRAC),
                                        (s16)(height >> G_TEXTURE_IMAGE_FRAC),
                                        (s16)g_nSpriteQuadVertexDepth,
                                        (s16)tile->width,
                                        (s16)tile->height,
                                        g_dwSpriteTopLeftColor,
                                        g_dwSpriteTopRightColor,
                                        g_dwSpriteBottomRightColor,
                                        g_dwSpriteBottomLeftColor);
            } else {
                gDPLoadTextureBlock((*displayList)++,
                                    pixels,
                                    G_IM_FMT_RGBA,
                                    G_IM_SIZ_16b,
                                    tile->width,
                                    tile->height,
                                    0,
                                    G_TX_CLAMP,
                                    G_TX_CLAMP,
                                    G_TX_NOMASK,
                                    G_TX_NOMASK,
                                    G_TX_NOLOD,
                                    G_TX_NOLOD);
                gSPTextureRectangle(
                    (*displayList)++,
                    SPRITE_MAX((s16)screenX, 0),
                    SPRITE_MAX((s16)screenY, 0),
                    SPRITE_MAX((s16)(screenX + width), 0),
                    SPRITE_MAX((s16)(screenY + height), 0),
                    G_TX_RENDERTILE,
                    (s16)screenX < 0 ?
                        -((s16)dsdx < 0 ?
                              SPRITE_MAX(((s16)screenX * (s16)dsdx) >> SPRITE_TEXTURE_CLIP_SHIFT,
                                         0) :
                              SPRITE_MIN(((s16)screenX * (s16)dsdx) >> SPRITE_TEXTURE_CLIP_SHIFT,
                                         0)) :
                        0,
                    screenY < 0 ?
                        -((s16)dtdy < 0 ?
                              SPRITE_MAX(((s16)screenY * (s16)dtdy) >> SPRITE_TEXTURE_CLIP_SHIFT,
                                         0) :
                              SPRITE_MIN(((s16)screenY * (s16)dtdy) >> SPRITE_TEXTURE_CLIP_SHIFT,
                                         0)) :
                        0,
                    dsdx,
                    dtdy);
            }
            tile = (SpriteTile *)((const u8 *)tile + sizeof(SpriteTile) +
                                  tile->width * tile->height * 2);
        }
    }
    if (g_nSpriteQuadBatchEnabled) {
        FlushMenuQuadBatch(displayList);
    }
}
