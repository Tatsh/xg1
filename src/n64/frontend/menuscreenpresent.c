#include "n64/frontend/menu.h"

#ifndef XG1_MENU_SCREEN_PRESENT_DEFINITION
#define XG1_MENU_SCREEN_PRESENT_DEFINITION
#endif

XG1_MENU_SCREEN_PRESENT_DEFINITION s32 IsMenuScreenPresent(void *descriptor) {
    u32 index;

    for (index = 0; index < (u32)g_nMenuScreenCount; index++) {
        if (g_adFrontendScreenLayers[index].descriptor == descriptor) {
            return 1;
        }
    }
    return 0;
}
