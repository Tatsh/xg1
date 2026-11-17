#include "n64/scrollingdecoration.h"

#include "n64/graphicsmemory.h"
#include "n64/matrix.h"

#define SCROLLING_DECORATION_RENDER_MODE                                                           \
    (AA_EN | Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_XLU | FORCE_BL |                    \
     GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA) |                                   \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))

/* shortcut: Stack layout and scheduling differ; recover original scratch use before matching. */
void RenderTwoLayerScrollingDecoration(const RacerCameraState *camera,
                                       DecorationScroll *object,
                                       s32 matrixBank) {
    RacerCameraState *cameraData = (RacerCameraState *)camera;
    f32 translation[4][4];
    f32(*translationMatrix)[4] = translation;

    object->renderable.displayListStart = g_pAlternateDisplayListCursor;
    BuildTranslationMatrixF(translationMatrix,
                            object->renderable.position[0] - cameraData->eyePosition[0],
                            object->renderable.position[1] - cameraData->eyePosition[1],
                            object->renderable.position[2] - cameraData->eyePosition[2]);
    PackFloatMatrixToRspFixed(translationMatrix,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount][matrixBank]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][matrixBank],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adScrollingDecorationSetup);
    gDPSetTileSize(g_pAlternateDisplayListCursor++, G_TX_RENDERTILE, 0, object->secondPhase, 0, 0);
    gDPSetTileSize(
        g_pAlternateDisplayListCursor++, G_TX_RENDERTILE + 1, object->firstPhase, 0, 0, 0);
    gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                    0,
                    0,
                    object->color[0],
                    object->color[1],
                    object->color[2],
                    SCROLLING_DECORATION_ALPHA);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adScrollingDecorationFirstLayer);
    gDPSetRenderMode(g_pAlternateDisplayListCursor++, SCROLLING_DECORATION_RENDER_MODE, 0);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adScrollingDecorationSecondLayer);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
