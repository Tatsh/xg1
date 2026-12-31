#include "n64/frontend/menu.h"

#ifndef XG1_MENU_SCREEN_CURRENT_DEFINITION
#define XG1_MENU_SCREEN_CURRENT_DEFINITION
#endif

XG1_MENU_SCREEN_CURRENT_DEFINITION void *GetCurrentMenuScreen(void) {
    if (g_nExecutingFrontendScreenLayerIndex >= 0) {
        return g_adFrontendScreenLayers[g_nExecutingFrontendScreenLayerIndex].descriptor;
    }
    return 0;
}
