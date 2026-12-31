#include "n64/scene/playlistoverlay.h"

#include "common/sceneanimation.h"
#include "n64/graphics/sprite.h"
#include "n64/hud/fullracehud.h"
#include "n64/resource/resource.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/scene/sceneplaylist.h"
#include "n64/transition/framebuffertransition.h"

enum {
    PLAYLIST_OVERLAY_WIDTH = 320,
    PLAYLIST_OVERLAY_HEIGHT = 240,
    PLAYLIST_OVERLAY_FOG_NEAR = 950,
    PLAYLIST_OVERLAY_FOG_FAR = 1000,
    PLAYLIST_OVERLAY_OPAQUE = 255,
    PLAYLIST_OVERLAY_SPRITE_X = 1056,
    PLAYLIST_OVERLAY_SPRITE_Y = 192,
    PLAYLIST_OVERLAY_SPRITE_SCALE = 65536
};

void RenderScenePlaylistOverlay(void) {
    if (g_nScreenTransitionPattern < 0) {
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetColorImage(g_pGraphicsCommandWriteCursor++,
                         G_IM_FMT_RGBA,
                         G_IM_SIZ_16b,
                         PLAYLIST_OVERLAY_WIDTH,
                         g_pRaceDepthBuffer);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
        gDPSetFillColor(g_pGraphicsCommandWriteCursor++,
                        ((u32)GPACK_ZDZ(G_MAXFBZ, 0) << 16) | GPACK_ZDZ(G_MAXFBZ, 0));
        gDPFillRectangle(g_pGraphicsCommandWriteCursor++,
                         0,
                         0,
                         PLAYLIST_OVERLAY_WIDTH - 1,
                         PLAYLIST_OVERLAY_HEIGHT - 1);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetColorImage(g_pGraphicsCommandWriteCursor++,
                         G_IM_FMT_RGBA,
                         G_IM_SIZ_16b,
                         PLAYLIST_OVERLAY_WIDTH,
                         g_pRaceColorBuffer);
        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    } else {
        g_nScreenTransitionDepthOnly = 1;
        RenderScreenTransitionPattern(0, 0, 0);
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPFogPosition(
        g_pGraphicsCommandWriteCursor++, PLAYLIST_OVERLAY_FOG_NEAR, PLAYLIST_OVERLAY_FOG_FAR);
    gDPSetFogColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, PLAYLIST_OVERLAY_OPAQUE);
    g_pSceneAnimationBackgroundRenderer = 0;
    UpdateAndDrawSceneAnimationSlots(g_pScenePlaylistOverlayAnimationState);
    g_pSceneAnimationBackgroundRenderer = RenderScreenTransitionPattern;
    BeginSpriteRendering(&g_pGraphicsCommandWriteCursor);
    gDPSetRenderMode(
        g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF | Z_CMP | ZMODE_XLU, G_RM_XLU_SURF2);
    gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PRIM);
    gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, G_MAXFBZ, 0);
    RenderSpriteWithUniformScale(&g_pGraphicsCommandWriteCursor,
                                 GetResourceHandlePointer(g_wScenePlaylistOverlaySpriteHandle),
                                 0,
                                 PLAYLIST_OVERLAY_SPRITE_X,
                                 PLAYLIST_OVERLAY_SPRITE_Y,
                                 PLAYLIST_OVERLAY_SPRITE_SCALE);
    EndSpriteRendering(&g_pGraphicsCommandWriteCursor);
    gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PIXEL);
}
