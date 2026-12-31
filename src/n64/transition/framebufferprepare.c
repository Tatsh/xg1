#include "common/random.h"
#include "n64/race/racegraphicsbegin.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/transition/framebuffertransition.h"
#include "n64/transition/menutransition.h"

void PrepareFramebufferTileTransition(s32 identifier, s32 progress) {
    Gfx **displayList = &g_pGraphicsCommandWriteCursor;
    FramebufferTileTransition **selection = &g_pFramebufferTileTransition;

    g_nFramebufferTileTransitionProgress = progress;
    gDPPipeSync((*displayList)++);
    gDPSetRenderMode((*displayList)++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    gDPSetCycleType((*displayList)++, G_CYC_FILL);
    gDPSetFillColor((*displayList)++, ((u32)GPACK_ZDZ(G_MAXFBZ, 0) << 16) | GPACK_ZDZ(G_MAXFBZ, 0));
    gDPFillRectangle(
        (*displayList)++, 0, 0, RACE_GRAPHICS_SCREEN_WIDTH - 1, RACE_GRAPHICS_SCREEN_HEIGHT - 1);
    gDPPipeSync((*displayList)++);
    gDPSetDepthImage((*displayList)++, g_pRaceColorBuffer);
    gDPSetColorImage((*displayList)++,
                     G_IM_FMT_RGBA,
                     G_IM_SIZ_16b,
                     RACE_GRAPHICS_SCREEN_WIDTH,
                     g_pRaceDepthBuffer);
    gDPSetCycleType((*displayList)++, G_CYC_1CYCLE);

    g_qwFramebufferScatterSeed = g_qwGameRandomState;
    *selection = g_adFramebufferTileTransitions;
    while (g_pFramebufferTileTransition->identifier &&
           g_pFramebufferTileTransition->identifier != identifier) {
        g_pFramebufferTileTransition++;
    }
}
