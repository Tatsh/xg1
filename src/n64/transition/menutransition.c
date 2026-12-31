#include "n64/transition/menutransition.h"

#include "n64/frontend/menufade.h"
#include "n64/frontend/menuworker.h"
#include "n64/graphics/framebuffer.h"
#include "n64/transition/framebuffertiles.h"

void RenderMenuTransitionFrame(s32 phase, s32 fade) {
    s32 visualState;

    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adMenuRenderSetupDisplayList);
    gSPPerspNormalize(g_pGraphicsCommandWriteCursor++, g_wMenuPerspectiveNormalization);
    visualState = g_nFrontendExitVisualState;
    if (visualState != MENU_WORKER_VISUAL_CLOSE_SCREENS &&
        visualState != MENU_WORKER_VISUAL_SCREENS_CLOSING) {
        if (visualState) {
            PrepareFramebufferTileTransition(MENU_TRANSITION_SCATTER_EFFECT,
                                             g_nFrontendExitVisualProgressFixed16);
        }
        if (phase == MENU_WORKER_WAIT_RACE || phase == MENU_WORKER_RACE_READY ||
            phase == MENU_WORKER_DRAIN_RENDERS ||
            (phase == MENU_WORKER_ACTIVE && g_nClearFramebufferBeforeMenuDraw)) {
            ClearFramebufferToRgb(0, 0, 0);
        }
        if (phase == MENU_WORKER_ACTIVE) {
            g_pMenuGraphicsFrame = g_nMenuFrameUseFirstBuffer ? g_pMenuGraphicsFrameBuffer0 :
                                                                g_pMenuGraphicsFrameBuffer1;
            g_nMenuFrameUseFirstBuffer = !g_nMenuFrameUseFirstBuffer;
            g_pMenuGraphicsFrame->matrixCount = 0;
            g_pMenuGraphicsFrame->vertexCount = 0;
            RenderMenuScreenStack(g_dwMenuTransitionRenderedFrames >=
                                  MENU_TRANSITION_EMPTY_CLEAR_DELAY);
            g_pMenuGraphicsFrame = 0;
        }
        if (fade) {
            DrawFullScreenColorOverlay(
                FRAMEBUFFER_TILE_MAX(0,
                                     FRAMEBUFFER_TILE_MIN(fade / MENU_TRANSITION_FADE_QUANTUM,
                                                          MENU_TRANSITION_COMPONENT_MAX)),
                MENU_TRANSITION_COMPONENT_MAX,
                MENU_TRANSITION_COMPONENT_MAX,
                MENU_TRANSITION_COMPONENT_MAX);
        }
    } else {
        SelectFramebufferTileTransition(MENU_TRANSITION_SCATTER_EFFECT,
                                        g_nFrontendExitVisualProgressFixed16);
    }
    if (g_nFrontendExitVisualState) {
        RenderFramebufferTileTransition();
        if (g_nFrontendExitVisualState == MENU_TRANSITION_VISUAL_START) {
            g_nFrontendExitVisualState = MENU_WORKER_VISUAL_CLOSE_SCREENS;
            g_nClearDepthBufferAtFrameStart = 0;
        }
    }
    AdvanceMenuScreenCloseCountdowns();
    g_dwMenuTransitionRenderedFrames++;
}
