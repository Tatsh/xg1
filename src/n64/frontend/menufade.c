#include "n64/frontend/menufade.h"

#include "n64/frontend/trackselectionupdate.h"
#include "n64/resource/localization.h"
#include "n64/resource/resource.h"
#include "n64/save/gamesaveread.h"

#define XG1_MENU_SCREEN_CURRENT_DEFINITION extern __inline__
#include "n64/frontend/menuscreencurrent.c"
#undef XG1_MENU_SCREEN_CURRENT_DEFINITION

#define XG1_MENU_SCREEN_CLOSE_DEFINITION extern __inline__
#include "n64/frontend/menuscreenclose.c"
#undef XG1_MENU_SCREEN_CLOSE_DEFINITION

#define XG1_MENU_SCREEN_LOOKUP_DEFINITION extern __inline__
#include "n64/frontend/menuscreenindex.c"
#undef XG1_MENU_SCREEN_LOOKUP_DEFINITION

void UpdateMenuScreenFadeTransition(void *context) {
    s32 index;
    MenuScreenDescriptor *screen;

    switch ((u32)g_nFrontendTransitionPhase) {
    case MENU_FADE_OUT:
        g_nFrontendTransitionOpacity += g_nFrontendTransitionOpeningStep;
        if (g_nFrontendTransitionOpacity >= MENU_FADE_OPAQUE || !g_nFrontendTransitionOpeningStep) {
            for (index = 0;; index++) {
                screen = GetMenuScreenAtIndex(index, 0);
                if (screen == (void *)g_apfnFrontendTransitionCallbacks) {
                    break;
                }
                if (screen != (void *)g_apfnTransientInterfaceMessageCallbacks &&
                    screen != (void *)g_apfnPakOperationCallbacks) {
                    g_pFrontendScreenBeforeTransition = screen;
                }
                RequestMenuScreenClose(screen);
            }
            g_nFrontendTransitionOpacity = MENU_FADE_OPAQUE;
            g_nFrontendTransitionPhase = MENU_FADE_LOAD;
        }
        break;
    case MENU_FADE_LOAD:
        if (g_adFrontendScreenLayers[0].descriptor == (void *)g_apfnFrontendTransitionCallbacks) {
            g_nClearFramebufferBeforeMenuDraw = MENU_FADE_CLEAR_FRAMEBUFFER;
            if (GetMenuScreenAtIndex(MENU_FADE_END, 0) ==
                (void *)g_apfnFrontendTransitionCallbacks) {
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
                RequestMenuScreenClose(GetCurrentMenuScreen());
            }
            g_nFrontendTransitionOpacity = MENU_FADE_OPAQUE;
            g_nFrontendTransitionPhase = MENU_FADE_IN;
        }
        break;
    case MENU_FADE_IN:
        g_nFrontendTransitionOpacity -= g_nFrontendTransitionClosingStep;
        if (g_nFrontendTransitionOpacity <= 0 || !g_nFrontendTransitionClosingStep) {
            RequestMenuScreenClose(GetCurrentMenuScreen());
        }
        break;
    }
}
