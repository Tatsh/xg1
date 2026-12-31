#include "n64/scene/scrollingquadpair.h"

#include "n64/graphics/raceviewport.h"
#include "n64/libultra/include/gu.h"
#include "n64/results/postraceresults.h"

#define SCROLLING_QUAD_RENDER_MODE                                                                 \
    (IM_RD | CVG_DST_FULL | FORCE_BL | Z_CMP | ZMODE_DEC |                                         \
     GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA) |                                      \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))

void RenderSceneAnimationScrollingQuadPair(void) {
    Mtx rotation;
    Mtx translation;
    Mtx *matrix;
    u32 i;
    f32 depth;

    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++,
                         G_FOG | G_LIGHTING | G_CULL_FRONT | G_CULL_BACK);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, SCROLLING_QUAD_RENDER_MODE, 0);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    for (i = 0; i < SCROLLING_QUAD_COUNT; i++) {
        depth = (s32)(g_nMenuWorkerFrameCounter *
                      g_adSceneAnimationScrollingQuadSettings[i].scrollSpeed) %
                    SCROLLING_QUAD_DEPTH_PERIOD -
                SCROLLING_QUAD_DEPTH_CENTER;
        matrix = &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank];
        guTranslate(&translation, 0, 0, depth);
        guRotateRPY((u32 *)&rotation,
                    g_adSceneAnimationScrollingQuadSettings[i].roll,
                    g_adSceneAnimationScrollingQuadSettings[i].pitch,
                    g_adSceneAnimationScrollingQuadSettings[i].yaw);
        guMtxCatL((u32 *)&translation, (u32 *)&rotation, (u32 *)matrix);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, matrix, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
        gSPVertex(g_pGraphicsCommandWriteCursor++,
                  g_adSceneAnimationScrollingQuadVertices,
                  SCROLLING_QUAD_VERTEX_COUNT,
                  0);
        gSP2Triangles(g_pGraphicsCommandWriteCursor++, 0, 1, 2, 0, 0, 2, 3, 0);
        gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++, G_FOG | G_CULL_BACK);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_2CYCLE);
}
