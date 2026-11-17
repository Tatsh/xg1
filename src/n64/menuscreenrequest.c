#include "n64/drafts/menufade.h"
#include "n64/menu.h"

#define XG1_MENU_SCREEN_PRESENT_DEFINITION extern __inline__
#include "n64/menuscreenpresent.c"
#undef XG1_MENU_SCREEN_PRESENT_DEFINITION

#define XG1_MENU_SCREEN_CLOSE_DEFINITION extern __inline__
#include "n64/menuscreenclose.c"
#undef XG1_MENU_SCREEN_CLOSE_DEFINITION

void RequestMenuScreenTransition(MenuScreenDescriptor *targetScreen,
                                 MenuScreenDescriptor *insertionScreen) {
    if (IsMenuScreenPresent(g_apfnFrontendTransitionCallbacks)) {
        RequestMenuScreenClose(g_apfnFrontendTransitionCallbacks);
    }

    g_pFrontendTransitionTargetScreen = targetScreen;
    g_pFrontendTransitionScreenFactory = 0;
    BeginFrontendScreenTransition(insertionScreen);
}
