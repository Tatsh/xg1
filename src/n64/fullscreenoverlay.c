#include "n64/libultra/include/gbi.h"
#include "n64/menutransition.h"

enum {
    FULL_SCREEN_OVERLAY_WIDTH = 320,
    FULL_SCREEN_OVERLAY_HEIGHT = 240,
    FULL_SCREEN_OVERLAY_COORD_SHIFT = 2
};

void DrawFullScreenColorOverlay(s32 alpha, s32 red, s32 green, s32 blue) {
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    if (alpha < MENU_TRANSITION_COMPONENT_MAX) {
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    } else {
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    }
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, red, green, blue, alpha);
    gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_NONE);
    gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_DISABLE);
    gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        (FULL_SCREEN_OVERLAY_WIDTH - 1) << FULL_SCREEN_OVERLAY_COORD_SHIFT,
                        (FULL_SCREEN_OVERLAY_HEIGHT - 1) << FULL_SCREEN_OVERLAY_COORD_SHIFT,
                        0,
                        0,
                        0,
                        0,
                        0);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_PERSP);
    gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_MAGICSQ);
}
