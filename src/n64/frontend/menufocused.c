#include "n64/frontend/menu.h"

void *GetFocusedMenuScreen(void) {
    if (g_nFocusedFrontendScreenLayerIndex >= 0) {
        if ((u32)g_nFocusedFrontendScreenLayerIndex < (u32)g_nMenuScreenCount) {
            return g_adFrontendScreenLayers[g_nFocusedFrontendScreenLayerIndex].descriptor;
        }
    }
    return 0;
}
