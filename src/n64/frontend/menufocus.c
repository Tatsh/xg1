#include "n64/frontend/menu.h"

void FocusMenuScreen(void *descriptor) {
    u32 index;

    for (index = 0; index < (u32)g_nMenuScreenCount; index++) {
        if (g_adFrontendScreenLayers[index].descriptor == descriptor) {
            g_nFocusedFrontendScreenLayerIndex = index;
            return;
        }
    }
    g_nFocusedFrontendScreenLayerIndex = MENU_SCREEN_INDEX_NONE;
}
