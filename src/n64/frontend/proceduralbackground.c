#include "n64/frontend/menubackground.h"
#include "n64/frontend/menuquad.h"
#include "n64/graphics/raceviewportcamera.h"
#include "n64/libultra/include/os.h"
#include "n64/resource/resource.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/transition/framebuffertiles.h"

#define PROCEDURAL_MENU_TINT(red, green, blue)                                                     \
    ((u32)(red) | ((u32)(green) << 8) | ((u32)(blue) << 16) | 0xff000000U)

void RenderProceduralMenuBackground(s32 red, s32 green, s32 blue, s32 opacity) {
    ProceduralMenuBackground *background;
    void *palette;
    /* The original frame reserves 64 unused bytes alongside the projection and model-view setup. */
    Mtx unused;

    background = GetResourceHandlePointer(g_wProceduralMenuBackgroundHandle);
    palette = GetResourceHandlePointer(background->paletteHandle);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    gDPSetTextureLUT(g_pGraphicsCommandWriteCursor++, G_TT_RGBA16);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              osVirtualToPhysical(&g_adMenuOrthographicProjection),
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              osVirtualToPhysical(&g_sMenuIdentityMatrix),
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPPerspNormalize(g_pGraphicsCommandWriteCursor++, g_wMenuPerspectiveNormalization);
    if (opacity >= PROCEDURAL_MENU_MAX_OPACITY) {
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    } else {
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    }
    gDPSetCombineLERP(g_pGraphicsCommandWriteCursor++,
                      SHADE,
                      TEXEL0,
                      SHADE_ALPHA,
                      TEXEL0,
                      0,
                      0,
                      0,
                      PRIMITIVE,
                      SHADE,
                      TEXEL0,
                      SHADE_ALPHA,
                      TEXEL0,
                      0,
                      0,
                      0,
                      PRIMITIVE);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, 0, 0, opacity);
    gDPLoadTLUT_pal256(g_pGraphicsCommandWriteCursor++, palette);
    gDPLoadTextureBlock(g_pGraphicsCommandWriteCursor++,
                        background->textures[g_nViewportMatrixBank].pixels,
                        G_IM_FMT_CI,
                        G_IM_SIZ_8b,
                        PROCEDURAL_MENU_TEXTURE_WIDTH,
                        PROCEDURAL_MENU_TEXTURE_HEIGHT,
                        0,
                        G_TX_MIRROR,
                        G_TX_MIRROR,
                        PROCEDURAL_MENU_TEXTURE_S_MASK,
                        PROCEDURAL_MENU_TEXTURE_T_MASK,
                        0,
                        0);
    if (background->plasmaEnabled) {
        QueueMenuTexturedQuadXY(
            &g_pGraphicsCommandWriteCursor,
            0,
            0,
            PROCEDURAL_MENU_SCREEN_WIDTH,
            PROCEDURAL_MENU_SCREEN_HEIGHT,
            0,
            (s16)(background->textureCoordinateScale * (f32)PROCEDURAL_MENU_TEXTURE_WIDTH),
            (s16)(background->textureCoordinateScale * (f32)PROCEDURAL_MENU_TEXTURE_HEIGHT),
            PROCEDURAL_MENU_BLACK_CORNER,
            PROCEDURAL_MENU_BLACK_CORNER,
            PROCEDURAL_MENU_BLACK_CORNER,
            PROCEDURAL_MENU_BLACK_CORNER);
    } else {
        QueueMenuTexturedQuadWithUv(
            &g_pGraphicsCommandWriteCursor,
            0,
            0,
            PROCEDURAL_MENU_SCREEN_WIDTH / 2,
            PROCEDURAL_MENU_SCREEN_HEIGHT / 2,
            0,
            0,
            0,
            ((s32)(background->textureCoordinateScale * (f32)PROCEDURAL_MENU_TEXTURE_WIDTH)
             << PROCEDURAL_MENU_UV_SHIFT) >>
                1,
            ((s32)(background->textureCoordinateScale * (f32)PROCEDURAL_MENU_TEXTURE_HEIGHT)
             << PROCEDURAL_MENU_UV_SHIFT) >>
                1,
            PROCEDURAL_MENU_TINT(red, green, blue),
            PROCEDURAL_MENU_TINT(red, green, blue),
            PROCEDURAL_MENU_BLACK_CORNER,
            PROCEDURAL_MENU_TINT(red, green, blue),
            1);
        QueueMenuTexturedQuadWithUv(
            &g_pGraphicsCommandWriteCursor,
            PROCEDURAL_MENU_SCREEN_WIDTH / 2,
            0,
            PROCEDURAL_MENU_SCREEN_WIDTH / 2,
            PROCEDURAL_MENU_SCREEN_HEIGHT / 2,
            0,
            ((s32)(background->textureCoordinateScale * (f32)PROCEDURAL_MENU_TEXTURE_WIDTH)
             << PROCEDURAL_MENU_UV_SHIFT) >>
                1,
            0,
            (s32)(background->textureCoordinateScale * (f32)PROCEDURAL_MENU_TEXTURE_WIDTH)
                << PROCEDURAL_MENU_UV_SHIFT,
            ((s32)(background->textureCoordinateScale * (f32)PROCEDURAL_MENU_TEXTURE_HEIGHT)
             << PROCEDURAL_MENU_UV_SHIFT) >>
                1,
            PROCEDURAL_MENU_TINT(red, green, blue),
            PROCEDURAL_MENU_TINT(red, green, blue),
            PROCEDURAL_MENU_TINT(red, green, blue),
            PROCEDURAL_MENU_BLACK_CORNER,
            0);
        QueueMenuTexturedQuadWithUv(
            &g_pGraphicsCommandWriteCursor,
            0,
            PROCEDURAL_MENU_SCREEN_HEIGHT / 2,
            PROCEDURAL_MENU_SCREEN_WIDTH / 2,
            PROCEDURAL_MENU_SCREEN_HEIGHT / 2,
            0,
            0,
            ((s32)(background->textureCoordinateScale * (f32)PROCEDURAL_MENU_TEXTURE_HEIGHT)
             << PROCEDURAL_MENU_UV_SHIFT) >>
                1,
            ((s32)(background->textureCoordinateScale * (f32)PROCEDURAL_MENU_TEXTURE_WIDTH)
             << PROCEDURAL_MENU_UV_SHIFT) >>
                1,
            (s32)(background->textureCoordinateScale * (f32)PROCEDURAL_MENU_TEXTURE_HEIGHT)
                << PROCEDURAL_MENU_UV_SHIFT,
            PROCEDURAL_MENU_TINT(red, green, blue),
            PROCEDURAL_MENU_BLACK_CORNER,
            PROCEDURAL_MENU_TINT(red, green, blue),
            PROCEDURAL_MENU_TINT(red, green, blue),
            0);
        QueueMenuTexturedQuadWithUv(
            &g_pGraphicsCommandWriteCursor,
            PROCEDURAL_MENU_SCREEN_WIDTH / 2,
            PROCEDURAL_MENU_SCREEN_HEIGHT / 2,
            PROCEDURAL_MENU_SCREEN_WIDTH / 2,
            PROCEDURAL_MENU_SCREEN_HEIGHT / 2,
            0,
            ((s32)(background->textureCoordinateScale * (f32)PROCEDURAL_MENU_TEXTURE_WIDTH)
             << PROCEDURAL_MENU_UV_SHIFT) >>
                1,
            ((s32)(background->textureCoordinateScale * (f32)PROCEDURAL_MENU_TEXTURE_HEIGHT)
             << PROCEDURAL_MENU_UV_SHIFT) >>
                1,
            (s32)(background->textureCoordinateScale * (f32)PROCEDURAL_MENU_TEXTURE_WIDTH)
                << PROCEDURAL_MENU_UV_SHIFT,
            (s32)(background->textureCoordinateScale * (f32)PROCEDURAL_MENU_TEXTURE_HEIGHT)
                << PROCEDURAL_MENU_UV_SHIFT,
            PROCEDURAL_MENU_BLACK_CORNER,
            PROCEDURAL_MENU_TINT(red, green, blue),
            PROCEDURAL_MENU_TINT(red, green, blue),
            PROCEDURAL_MENU_TINT(red, green, blue),
            1);
    }
    FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
}
