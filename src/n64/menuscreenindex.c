#include "n64/drafts/menufade.h"
#include "n64/menuworker.h"

static __inline__ s32 GetCurrentOrFirstMenuScreenIndex(void) {
    s32 current = g_nExecutingFrontendScreenLayerIndex;

    return current < 0 ? 0 : current;
}

#ifndef XG1_MENU_SCREEN_LOOKUP_DEFINITION
#define XG1_MENU_SCREEN_LOOKUP_DEFINITION

void InsertMenuScreen(MenuScreenDescriptor *descriptor, s32 index, u32 flags) {
    s32 insertion;
    s32 executing;
    u32 cursor;

    if (index == MENU_FADE_FIRST) {
        insertion = 0;
    } else if (index == MENU_FADE_CURRENT) {
        insertion = GetCurrentOrFirstMenuScreenIndex();
    } else if (index == MENU_FADE_AFTER_CURRENT) {
        executing = g_nExecutingFrontendScreenLayerIndex;
        insertion = executing >= 0 ? executing + 1 : g_nMenuScreenCount;
    } else {
        insertion = index;
        if (insertion == MENU_FADE_END) {
            insertion = g_nMenuScreenCount;
        }
    }

    if (g_nFocusedFrontendScreenLayerIndex >= insertion) {
        g_nFocusedFrontendScreenLayerIndex++;
    }
    if (g_nExecutingFrontendScreenLayerIndex >= insertion) {
        g_nExecutingFrontendScreenLayerIndex++;
    }
    cursor = g_nMenuScreenCount;
    if ((u32)insertion < cursor) {
        do {
            g_adFrontendScreenLayers[cursor] = g_adFrontendScreenLayers[cursor - 1];
            cursor--;
        } while ((u32)insertion < cursor);
    }
    g_nMenuScreenCount++;
    g_adFrontendScreenLayers[insertion].descriptor = descriptor;
    g_adFrontendScreenLayers[insertion].flags = MENU_SCREEN_ACTIVE;
    g_adFrontendScreenLayers[insertion].updateFrameCount = 0;
    if (flags & MENU_FADE_FOCUS) {
        g_nFocusedFrontendScreenLayerIndex = insertion;
    }
}

#endif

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
