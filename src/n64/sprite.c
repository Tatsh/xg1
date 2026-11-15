#include "sprite.h"

enum { SPRITE_QUAD_BATCH_ENABLED = 1 };

void WriteInterfaceRenderMode(Gfx **displayList, s32 antialias) {
    gDPPipeSync((*displayList)++);
    if (antialias) {
        gDPSetRenderMode(*displayList, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    } else {
        gDPSetRenderMode(*displayList, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    }
}

void BeginSpriteRendering(Gfx **displayList) {
    gSPDisplayList((*displayList)++, g_adSpriteDrawingSetupDisplayList);
    g_pCachedSpritePalette = 0;
    g_nSpriteQuadBatchEnabled = 0;
    g_nSpriteQuadVertexDepth = 0;
}

void UseSpriteTextureRectangleRendering(Gfx **displayList) {
    gDPPipeSync((*displayList)++);
    gDPSetTexturePersp((*displayList)++, G_TP_NONE);
    g_nSpriteQuadBatchEnabled = 0;
    g_nSpriteQuadVertexDepth = 0;
}

void EnableBatchedSpriteQuadDrawing(Gfx **displayList, s32 depth) {
    gDPPipeSync((*displayList)++);
    gDPSetTexturePersp((*displayList)++, G_TP_PERSP);
    g_nSpriteQuadBatchEnabled = SPRITE_QUAD_BATCH_ENABLED;
    g_nSpriteQuadVertexDepth = depth;
}

void RenderSpriteWithAxisScales(Gfx **displayList,
                                const SpriteFrame *frames,
                                u32 frameIndex,
                                s16 x,
                                s16 y,
                                u32 scaleXFixed16,
                                u32 scaleYFixed16) {
    RenderScaledTiledSpriteFrame(
        displayList, frames, frameIndex, x, y, scaleXFixed16, scaleYFixed16, 0);
}

void RenderSpriteWithUniformScale(
    Gfx **displayList, const SpriteFrame *frames, u32 frameIndex, s16 x, s16 y, u32 scaleFixed16) {
    RenderScaledTiledSpriteFrame(
        displayList, frames, frameIndex, x, y, scaleFixed16, scaleFixed16, 0);
}

void EndSpriteRendering(Gfx **displayList) {
    gDPPipeSync((*displayList)++);
    gDPSetTexturePersp((*displayList)++, G_TP_PERSP);
}
