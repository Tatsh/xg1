#include "n64/graphics/layeredimage.h"

#include "n64/frontend/menuquad.h"
#include "n64/graphics/raceviewport.h"
#include "n64/libultra/include/gu.h"
#include "n64/runtime/graphicsmemory.h"

enum {
    LAYERED_IMAGE_SHADOW_X = 16,
    LAYERED_IMAGE_SHADOW_Y = -84,
    LAYERED_IMAGE_Y = -96,
    LAYERED_IMAGE_SHADOW_ALPHA = 192,
    LAYERED_IMAGE_FULL_TEXTURE_SCALE = 0xffff,
    LAYERED_IMAGE_RESTORED_TEXTURE_SCALE = 0x8000
};

#define LAYERED_IMAGE_PITCH 90.0f
#define LAYERED_IMAGE_YAW 180.0f
#define LAYERED_IMAGE_SCALE_FIXED16 0x1c000U
#define LAYERED_IMAGE_FOREGROUND_RENDER_MODE                                                       \
    (AA_EN | IM_RD | CVG_DST_CLAMP | ZMODE_OPA | ALPHA_CVG_SEL |                                   \
     GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM) |                                    \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM))

void RenderSceneAnimationLayeredImage(SceneAnimationSlot *slot) {
    Mtx *matrix = &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank];

    if (ApplySceneAnimationModelTransform(slot)) {
        guRotateRPY((u32 *)matrix, 0.0f, LAYERED_IMAGE_PITCH, LAYERED_IMAGE_YAW);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, matrix, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
        BeginSpriteRendering(&g_pGraphicsCommandWriteCursor);
        EnableBatchedSpriteQuadDrawing(&g_pGraphicsCommandWriteCursor, 0);
        gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++,
                             G_CULL_FRONT | G_CULL_BACK | G_FOG | G_LIGHTING);
        gSPTexture(g_pGraphicsCommandWriteCursor++,
                   LAYERED_IMAGE_FULL_TEXTURE_SCALE,
                   LAYERED_IMAGE_FULL_TEXTURE_SCALE,
                   0,
                   G_TX_RENDERTILE,
                   G_ON);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, 0, 0, LAYERED_IMAGE_SHADOW_ALPHA);
        RenderSpriteWithUniformScale(&g_pGraphicsCommandWriteCursor,
                                     g_pSceneAnimationLayeredAtlas,
                                     0,
                                     LAYERED_IMAGE_SHADOW_X,
                                     LAYERED_IMAGE_SHADOW_Y,
                                     LAYERED_IMAGE_SCALE_FIXED16);
        FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, LAYERED_IMAGE_FOREGROUND_RENDER_MODE, 0);
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_DECALRGBA, G_CC_DECALRGBA);
        RenderSpriteWithUniformScale(&g_pGraphicsCommandWriteCursor,
                                     g_pSceneAnimationLayeredAtlas,
                                     0,
                                     0,
                                     LAYERED_IMAGE_Y,
                                     LAYERED_IMAGE_SCALE_FIXED16);
        EndSpriteRendering(&g_pGraphicsCommandWriteCursor);
        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_2CYCLE);
        gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_BACK | G_FOG | G_LIGHTING);
        gSPTexture(g_pGraphicsCommandWriteCursor++,
                   LAYERED_IMAGE_RESTORED_TEXTURE_SCALE,
                   LAYERED_IMAGE_RESTORED_TEXTURE_SCALE,
                   0,
                   G_TX_RENDERTILE,
                   G_ON);
    }
}
