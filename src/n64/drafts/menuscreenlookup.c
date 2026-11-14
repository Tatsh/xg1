#include "n64/menuworker.h"

MenuScreenDescriptor *GetMenuScreenAtIndex(s32 index, u32 *flags) {
    s32 current;

    if (index == MENU_SCREEN_LOOKUP_FIRST) {
        index = 0;
    } else if (index == MENU_SCREEN_LOOKUP_CURRENT_OR_FIRST) {
        current = g_nExecutingFrontendScreenLayerIndex;
        index = current < 0 ? 0 : current;
    } else if (index == MENU_SCREEN_LOOKUP_AFTER_CURRENT_OR_END) {
        current = g_nExecutingFrontendScreenLayerIndex;
        index = current < 0 ? g_nMenuScreenCount : current + 1;
    } else if (index == MENU_SCREEN_LOOKUP_END) {
        index = g_nMenuScreenCount;
    }
    if (index < 0 && (u32)index >= (u32)g_nMenuScreenCount) {
        return 0;
    }
    if (flags) {
        *flags = g_adFrontendScreenLayers[index].flags;
    }
    return g_adFrontendScreenLayers[index].descriptor;
}
