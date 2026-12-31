#include "n64/frontend/menustack.h"
#include "n64/graphics/framebuffer.h"
#include "n64/pak/pakdispatcher.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/transition/menutransition.h"

enum { MENU_EMPTY_BACKGROUND_WHITE = 255 };

void RenderMenuScreenStack(s32 clearIfEmpty) {
    u32 index;
    s32 rendered;
    MenuScreenLayer *layer;

    rendered = 0;
    for (index = 0; index < (u32)g_nMenuScreenCount; index++) {
        layer = &g_adFrontendScreenLayers[index];
        if (!(layer->flags & (MENU_STACK_INITIALIZE_PENDING | MENU_SCREEN_CLOSE_REQUESTED))) {
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      &g_adMenuOrthographicProjection,
                      G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      &g_sMenuIdentityMatrix,
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            g_nExecutingFrontendScreenLayerIndex = index;
            ((MenuScreenLifecyclePrefix *)layer->descriptor)
                ->render(g_adFrontendControllerInputs, layer->flags & MENU_STACK_FOCUSED);
            index = g_nExecutingFrontendScreenLayerIndex;
            g_nExecutingFrontendScreenLayerIndex = MENU_SCREEN_INDEX_NONE;
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            rendered = 1;
        }
    }
    if (!rendered && clearIfEmpty) {
        ClearFramebufferToRgb(
            MENU_EMPTY_BACKGROUND_WHITE, MENU_EMPTY_BACKGROUND_WHITE, MENU_EMPTY_BACKGROUND_WHITE);
    }
}
