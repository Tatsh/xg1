#include "n64/frontend/menubackground.h"
#include "n64/frontend/menuquad.h"
#include "n64/libultra/include/os.h"
#include "n64/resource/resource.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/transition/framebuffertiles.h"

void DrawMenuBackgroundOverlayTexture(s32 opacity) {
    ProceduralMenuBackground *background;
    void *texture;

    background = GetResourceHandlePointer(g_wProceduralMenuBackgroundHandle);
    if (background->overlayTextureHandle) {
        texture = GetResourceHandlePointer(background->overlayTextureHandle);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetTextureLUT(g_pGraphicsCommandWriteCursor++, G_TT_NONE);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  osVirtualToPhysical(&g_adMenuOrthographicProjection),
                  G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  osVirtualToPhysical(&g_sMenuIdentityMatrix),
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPPerspNormalize(g_pGraphicsCommandWriteCursor++, g_wMenuPerspectiveNormalization);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetCombineLERP(g_pGraphicsCommandWriteCursor++,
                          0,
                          0,
                          0,
                          TEXEL0,
                          TEXEL0,
                          0,
                          PRIMITIVE,
                          0,
                          0,
                          0,
                          0,
                          TEXEL0,
                          TEXEL0,
                          0,
                          PRIMITIVE,
                          0);
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, 0, 0, opacity);
        gDPLoadTextureBlock(g_pGraphicsCommandWriteCursor++,
                            texture,
                            G_IM_FMT_RGBA,
                            G_IM_SIZ_16b,
                            PROCEDURAL_MENU_TEXTURE_WIDTH,
                            PROCEDURAL_MENU_TEXTURE_HEIGHT,
                            0,
                            G_TX_CLAMP,
                            G_TX_CLAMP,
                            0,
                            0,
                            0,
                            0);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                0,
                                0,
                                PROCEDURAL_MENU_SCREEN_WIDTH,
                                PROCEDURAL_MENU_SCREEN_HEIGHT,
                                0,
                                PROCEDURAL_MENU_TEXTURE_WIDTH,
                                PROCEDURAL_MENU_TEXTURE_HEIGHT,
                                0,
                                0,
                                0,
                                0);
        FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
        gDPSetTextureLUT(g_pGraphicsCommandWriteCursor++, G_TT_RGBA16);
    }
}
