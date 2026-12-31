#include "n64/frontend/menufade.h"
#include "n64/frontend/menuworker.h"

#ifndef XG1_MENU_SCREEN_LOOKUP_DEFINITION
#define XG1_MENU_SCREEN_LOOKUP_DEFINITION
#endif

static __inline__ s32 GetCurrentOrFirstMenuScreenIndex(void) {
    s32 current = g_nExecutingFrontendScreenLayerIndex;

    return current < 0 ? 0 : current;
}

XG1_MENU_SCREEN_LOOKUP_DEFINITION MenuScreenDescriptor *GetMenuScreenAtIndex(s32 index,
                                                                             u32 *flags) {
    s32 selected;

    if (index == MENU_SCREEN_LOOKUP_FIRST) {
        selected = 0;
    } else if (index == MENU_SCREEN_LOOKUP_CURRENT_OR_FIRST) {
        selected = GetCurrentOrFirstMenuScreenIndex();
    } else if (index == MENU_SCREEN_LOOKUP_AFTER_CURRENT_OR_END) {
        selected = g_nExecutingFrontendScreenLayerIndex < 0 ?
                       g_nMenuScreenCount :
                       g_nExecutingFrontendScreenLayerIndex + 1;
    } else if (index == MENU_SCREEN_LOOKUP_END) {
        selected = g_nMenuScreenCount;
    } else {
        selected = index;
    }
    if (selected < 0 && (u32)selected >= (u32)g_nMenuScreenCount) {
        return 0;
    }
    if (flags) {
        *flags = g_adFrontendScreenLayers[selected].flags;
    }
    return g_adFrontendScreenLayers[selected].descriptor;
}
