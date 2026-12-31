#include "n64/frontend/menubackground.h"
#include "n64/frontend/menuquad.h"
#include "n64/libultra/include/os.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/transition/framebuffertiles.h"

enum { MENU_EDGE_HORIZONTAL_THICKNESS = 32, MENU_EDGE_VERTICAL_THICKNESS = 24 };

#define MENU_EDGE_OPAQUE_WHITE 0xffffffffU
#define MENU_EDGE_TRANSPARENT_WHITE 0x00ffffffU

void DrawMenuEdgeGradientFrame(void) {
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              osVirtualToPhysical(&g_adMenuOrthographicProjection),
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              osVirtualToPhysical(&g_sMenuIdentityMatrix),
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPPerspNormalize(g_pGraphicsCommandWriteCursor++, g_wMenuPerspectiveNormalization);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            0,
                            0,
                            MENU_EDGE_HORIZONTAL_THICKNESS,
                            PROCEDURAL_MENU_SCREEN_HEIGHT,
                            0,
                            0,
                            0,
                            MENU_EDGE_OPAQUE_WHITE,
                            MENU_EDGE_TRANSPARENT_WHITE,
                            MENU_EDGE_TRANSPARENT_WHITE,
                            MENU_EDGE_OPAQUE_WHITE);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            PROCEDURAL_MENU_SCREEN_WIDTH - MENU_EDGE_HORIZONTAL_THICKNESS,
                            0,
                            MENU_EDGE_HORIZONTAL_THICKNESS,
                            PROCEDURAL_MENU_SCREEN_HEIGHT,
                            0,
                            0,
                            0,
                            MENU_EDGE_TRANSPARENT_WHITE,
                            MENU_EDGE_OPAQUE_WHITE,
                            MENU_EDGE_OPAQUE_WHITE,
                            MENU_EDGE_TRANSPARENT_WHITE);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            0,
                            0,
                            PROCEDURAL_MENU_SCREEN_WIDTH,
                            MENU_EDGE_VERTICAL_THICKNESS,
                            0,
                            0,
                            0,
                            MENU_EDGE_OPAQUE_WHITE,
                            MENU_EDGE_OPAQUE_WHITE,
                            MENU_EDGE_TRANSPARENT_WHITE,
                            MENU_EDGE_TRANSPARENT_WHITE);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            0,
                            PROCEDURAL_MENU_SCREEN_HEIGHT - MENU_EDGE_VERTICAL_THICKNESS,
                            PROCEDURAL_MENU_SCREEN_WIDTH,
                            MENU_EDGE_VERTICAL_THICKNESS,
                            0,
                            0,
                            0,
                            MENU_EDGE_TRANSPARENT_WHITE,
                            MENU_EDGE_TRANSPARENT_WHITE,
                            MENU_EDGE_OPAQUE_WHITE,
                            MENU_EDGE_OPAQUE_WHITE);
    FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
}
