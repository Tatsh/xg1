#include "n64/drafts/menufade.h"
#include "n64/menu.h"

void TransitionUsingFrontendScreenFactory(FrontendTransitionScreenFactory factory,
                                          MenuScreenDescriptor *insertionScreen) {
    u32 count;
    u32 index;
    s32 fadePresent;
    MenuScreenLayer *layer;
    void *fadeScreen;

    count = g_nMenuScreenCount;
    index = 0;
    fadeScreen = g_apfnFrontendTransitionCallbacks;
    if (count != 0) {
        fadePresent = 1;
        layer = g_adFrontendScreenLayers;
        do {
            if (layer->descriptor == fadeScreen) {
                goto fade_found;
            }
            index++;
            layer++;
        } while (index < count);
    }
    fadePresent = 0;

fade_found:
    if (fadePresent) {
        count = g_nMenuScreenCount;
        fadeScreen = g_apfnFrontendTransitionCallbacks;
        if (count != 0) {
            index = 0;
            do {
                if (g_adFrontendScreenLayers[index].descriptor == fadeScreen) {
                    g_adFrontendScreenLayers[index].flags |= MENU_SCREEN_CLOSE_REQUESTED;
                    g_adFrontendScreenLayers[index].updateFrameCount =
                        MENU_SCREEN_CLOSE_DELAY_FRAMES;
                }
                index++;
            } while (index < count);
        }
    }

    g_pFrontendTransitionScreenFactory = factory;
    g_pFrontendTransitionTargetScreen = 0;
    BeginFrontendScreenTransition(insertionScreen);
}
