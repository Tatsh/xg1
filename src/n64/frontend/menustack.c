#include "n64/frontend/menustack.h"

#include "n64/frontend/menuinput.h"
#include "n64/pak/pakdispatcher.h"

s32 UpdateMenuScreenStack(void) {
    u32 i;
    u32 j;
    u32 active;
    MenuScreenLayer *layer;

    for (i = 0; i < (u32)g_nMenuScreenCount; i++) {
        if (g_adFrontendScreenLayers[i].flags & MENU_STACK_INITIALIZE_PENDING) {
            g_nExecutingFrontendScreenLayerIndex = i;
            ((MenuScreenLifecyclePrefix *)g_adFrontendScreenLayers[i].descriptor)
                ->initialize(g_adFrontendControllerInputs);
            i = g_nExecutingFrontendScreenLayerIndex;
            g_nExecutingFrontendScreenLayerIndex = MENU_SCREEN_INDEX_NONE;
            g_adFrontendScreenLayers[i].flags &= ~MENU_STACK_INITIALIZE_PENDING;
            g_adFrontendScreenLayers[i].updateFrameCount =
                ((MenuScreenLifecyclePrefix *)g_adFrontendScreenLayers[i].descriptor)
                    ->updateInterval;
        } else if (g_adFrontendScreenLayers[i].flags & MENU_SCREEN_REMOVAL_PENDING) {
            g_nExecutingFrontendScreenLayerIndex = i;
            ((MenuScreenLifecyclePrefix *)g_adFrontendScreenLayers[i].descriptor)
                ->release(g_adFrontendControllerInputs);
            g_nExecutingFrontendScreenLayerIndex = MENU_SCREEN_INDEX_NONE;
            g_nMenuScreenCount--;
            if ((u32)g_nFocusedFrontendScreenLayerIndex >= i) {
                g_nFocusedFrontendScreenLayerIndex--;
            }
            for (j = i; j < (u32)g_nMenuScreenCount; j++) {
                g_adFrontendScreenLayers[j] = g_adFrontendScreenLayers[j + 1];
            }
            i--;
        }
    }
    for (i = 0; i < (u32)g_nMenuScreenCount; i++) {
        layer = &g_adFrontendScreenLayers[i];
        if (!(layer->flags & (MENU_STACK_INITIALIZE_PENDING | MENU_SCREEN_CLOSE_REQUESTED))) {
            layer->updateFrameCount++;
            if (layer->updateFrameCount >=
                ((MenuScreenLifecyclePrefix *)layer->descriptor)->updateInterval) {
                active = layer->flags & MENU_STACK_FOCUSED;
                layer->updateFrameCount = 0;
                if (active) {
                    UpdateMenuControllerInput();
                }
                g_nExecutingFrontendScreenLayerIndex = i;
                ((MenuScreenLifecyclePrefix *)layer->descriptor)
                    ->update(g_adFrontendControllerInputs, active);
                i = g_nExecutingFrontendScreenLayerIndex;
                g_nExecutingFrontendScreenLayerIndex = MENU_SCREEN_INDEX_NONE;
            }
        }
    }
    for (i = 0; i < (u32)g_nMenuScreenCount; i++) {
        if (i == (u32)g_nFocusedFrontendScreenLayerIndex) {
            g_adFrontendScreenLayers[i].flags |= MENU_STACK_FOCUSED;
        } else {
            g_adFrontendScreenLayers[i].flags &= ~MENU_STACK_FOCUSED;
        }
    }
    return g_nMenuScreenCount != 0;
}
