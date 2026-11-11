#include "n64/drafts/menufade.h"

#include "n64/drafts/gamesaveread.h"
#include "n64/drafts/trackselectionupdate.h"
#include "n64/resource.h"

void UpdateMenuScreenFadeTransition(void *context) {
    s32 index, selected, executing, currentOrFirst;
    u32 layer, count, screenCount;
    MenuScreenDescriptor *screen;

    switch ((u32)g_nFrontendTransitionPhase) {
    case MENU_FADE_OUT:
        g_nFrontendTransitionOpacity += g_nFrontendTransitionOpeningStep;
        if (g_nFrontendTransitionOpacity >= MENU_FADE_OPAQUE || !g_nFrontendTransitionOpeningStep) {
            screenCount = g_nMenuScreenCount;
            executing = g_nExecutingFrontendScreenLayerIndex;
            currentOrFirst = executing >= 0 ? executing : 0;
            for (index = 0;; index++) {
                if (index == MENU_FADE_FIRST) {
                    selected = 0;
                } else if (index == MENU_FADE_CURRENT) {
                    selected = currentOrFirst;
                } else if (index == MENU_FADE_AFTER_CURRENT) {
                    selected = executing >= 0 ? executing + 1 : g_nMenuScreenCount;
                } else if (index == MENU_FADE_END) {
                    selected = g_nMenuScreenCount;
                } else {
                    selected = index;
                }
                if (selected < 0 && (u32)selected >= screenCount) {
                    screen = 0;
                } else {
                    screen = g_adFrontendScreenLayers[selected].descriptor;
                }
                if (screen == (void *)g_apfnFrontendTransitionCallbacks) {
                    break;
                }
                if (screen != (void *)g_apfnTransientInterfaceMessageCallbacks &&
                    screen != (void *)g_apfnPakOperationCallbacks) {
                    g_pFrontendScreenBeforeTransition = screen;
                }
                for (layer = 0; layer < screenCount; layer++) {
                    if (g_adFrontendScreenLayers[layer].descriptor == screen) {
                        g_adFrontendScreenLayers[layer].flags |= MENU_SCREEN_CLOSE_REQUESTED;
                        g_adFrontendScreenLayers[layer].updateFrameCount =
                            MENU_SCREEN_CLOSE_DELAY_FRAMES;
                    }
                }
            }
            g_nFrontendTransitionOpacity = MENU_FADE_OPAQUE;
            g_nFrontendTransitionPhase = MENU_FADE_LOAD;
        }
        break;
    case MENU_FADE_LOAD:
        if (g_adFrontendScreenLayers[0].descriptor == (void *)g_apfnFrontendTransitionCallbacks) {
            g_nClearFramebufferBeforeMenuDraw = MENU_FADE_CLEAR_FRAMEBUFFER;
            if (g_nMenuScreenCount < 0) {
                screen = 0;
            } else {
                screen = g_adFrontendScreenLayers[g_nMenuScreenCount].descriptor;
            }
            if (screen == (void *)g_apfnFrontendTransitionCallbacks) {
                CompactMovableResourceHeap();
                if (g_dwPendingInterfaceStringTableSelection &&
                    g_dwPendingInterfaceStringTableSelection != GetMenuLocalizationIdentifier()) {
                    LoadMenuLocalization(g_dwPendingInterfaceStringTableSelection);
                }
            }
            if (g_pFrontendTransitionTargetScreen) {
                InsertMenuScreen(
                    g_pFrontendTransitionTargetScreen, MENU_FADE_CURRENT, MENU_FADE_FOCUS);
            } else if (g_pFrontendTransitionScreenFactory) {
                InsertMenuScreen(g_pFrontendTransitionScreenFactory(context),
                                 MENU_FADE_CURRENT,
                                 MENU_FADE_FOCUS);
            } else {
                screen =
                    g_nExecutingFrontendScreenLayerIndex >= 0 ?
                        g_adFrontendScreenLayers[g_nExecutingFrontendScreenLayerIndex].descriptor :
                        0;
                count = g_nMenuScreenCount;
                for (layer = 0; layer < count; layer++) {
                    if (g_adFrontendScreenLayers[layer].descriptor == screen) {
                        g_adFrontendScreenLayers[layer].flags |= MENU_SCREEN_CLOSE_REQUESTED;
                        g_adFrontendScreenLayers[layer].updateFrameCount =
                            MENU_SCREEN_CLOSE_DELAY_FRAMES;
                    }
                }
            }
            g_nFrontendTransitionOpacity = MENU_FADE_OPAQUE;
            g_nFrontendTransitionPhase = MENU_FADE_IN;
        }
        break;
    case MENU_FADE_IN:
        g_nFrontendTransitionOpacity -= g_nFrontendTransitionClosingStep;
        if (g_nFrontendTransitionOpacity <= 0 || !g_nFrontendTransitionClosingStep) {
            screen = g_nExecutingFrontendScreenLayerIndex >= 0 ?
                         g_adFrontendScreenLayers[g_nExecutingFrontendScreenLayerIndex].descriptor :
                         0;
            count = g_nMenuScreenCount;
            for (layer = 0; layer < count; layer++) {
                if (g_adFrontendScreenLayers[layer].descriptor == screen) {
                    g_adFrontendScreenLayers[layer].flags |= MENU_SCREEN_CLOSE_REQUESTED;
                    g_adFrontendScreenLayers[layer].updateFrameCount =
                        MENU_SCREEN_CLOSE_DELAY_FRAMES;
                }
            }
        }
        break;
    }
}
