#include "n64/frontend/menu.h"

s32 IsFrontendScreenClosing(void *descriptor) {
    u32 index;

    for (index = 0; index < (u32)g_nMenuScreenCount; index++) {
        if (g_adFrontendScreenLayers[index].descriptor == descriptor) {
            if (g_adFrontendScreenLayers[index].flags & MENU_SCREEN_CLOSE_REQUESTED) {
                return 1;
            }
            if (g_adFrontendScreenLayers[index].flags & MENU_SCREEN_REMOVAL_PENDING) {
                return 1;
            }
        }
    }
    return 0;
}

s32 GetMenuScreenCount(void) {
    return g_nMenuScreenCount;
}
