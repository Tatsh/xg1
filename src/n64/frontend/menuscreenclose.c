#include "n64/frontend/menu.h"

#ifndef XG1_MENU_SCREEN_CLOSE_DEFINITION
#define XG1_MENU_SCREEN_CLOSE_DEFINITION
#endif

XG1_MENU_SCREEN_CLOSE_DEFINITION void RequestMenuScreenClose(void *descriptor) {
    u32 index;

    for (index = 0; index < (u32)g_nMenuScreenCount; index++) {
        if (g_adFrontendScreenLayers[index].descriptor == descriptor) {
            g_adFrontendScreenLayers[index].flags |= MENU_SCREEN_CLOSE_REQUESTED;
            g_adFrontendScreenLayers[index].updateFrameCount = MENU_SCREEN_CLOSE_DELAY_FRAMES;
        }
    }
}
