#include "n64/transition/framebuffertiles.h"
#include "n64/transition/menutransition.h"
#include "n64/transition/transitionpattern.h"

void PrepareFramebufferScatterFade(s32 progress) {
    s32 opacity = progress;

    opacity = TRANSITION_MAX(
        TRANSITION_MIN(opacity / MENU_TRANSITION_FADE_QUANTUM, MENU_TRANSITION_COMPONENT_MAX), 0);

    DrawFullScreenColorOverlay(MENU_TRANSITION_COMPONENT_MAX, opacity, opacity, opacity);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_FRONT | G_CULL_BACK);
    gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_NOISE);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineLERP(g_pGraphicsCommandWriteCursor++,
                      TEXEL0,
                      PRIMITIVE,
                      SHADE_ALPHA,
                      PRIMITIVE,
                      0,
                      0,
                      0,
                      PRIMITIVE,
                      TEXEL0,
                      PRIMITIVE,
                      SHADE_ALPHA,
                      PRIMITIVE,
                      0,
                      0,
                      0,
                      PRIMITIVE);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                    0,
                    0,
                    MENU_TRANSITION_COMPONENT_MAX,
                    MENU_TRANSITION_COMPONENT_MAX,
                    MENU_TRANSITION_COMPONENT_MAX,
                    ~opacity);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_sMenuPerspectiveViewProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPPerspNormalize(g_pGraphicsCommandWriteCursor++, g_wMenuPerspectiveNormalization);
}
