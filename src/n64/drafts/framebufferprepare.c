#include "common/random.h"
#include "n64/drafts/scatteredtile.h"
#include "n64/framebuffertransition.h"
#include "n64/graphicsmemory.h"
#include "n64/racegraphicsbegin.h"

void PrepareFramebufferTileTransition(s32 identifier, s32 progress) {
    g_nFramebufferTileTransitionProgress = progress;
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
    gDPSetFillColor(g_pGraphicsCommandWriteCursor++,
                    ((u32)GPACK_ZDZ(G_MAXFBZ, 0) << 16) | GPACK_ZDZ(G_MAXFBZ, 0));
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++,
                     0,
                     0,
                     RACE_GRAPHICS_SCREEN_WIDTH - 1,
                     RACE_GRAPHICS_SCREEN_HEIGHT - 1);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetDepthImage(g_pGraphicsCommandWriteCursor++, g_pRaceDepthBuffer);
    gDPSetColorImage(g_pGraphicsCommandWriteCursor++,
                     G_IM_FMT_RGBA,
                     G_IM_SIZ_16b,
                     RACE_GRAPHICS_SCREEN_WIDTH,
                     g_pRaceColorBuffer);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);

    g_qwFramebufferScatterSeed = g_qwGameRandomState;
    g_pFramebufferTileTransition = g_adFramebufferTileTransitions;
    while (g_pFramebufferTileTransition->identifier &&
           g_pFramebufferTileTransition->identifier != identifier) {
        g_pFramebufferTileTransition++;
    }
}
