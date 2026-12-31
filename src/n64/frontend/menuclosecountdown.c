#include "common/random.h"
#include "n64/frontend/menu.h"

void AdvanceMenuScreenCloseCountdowns(void) {
    u32 index;

    for (index = 0; index < (u32)g_nMenuScreenCount; index++) {
        if (g_adFrontendScreenLayers[index].flags & MENU_SCREEN_CLOSE_REQUESTED) {
            if (g_adFrontendScreenLayers[index].updateFrameCount <= 0) {
                g_adFrontendScreenLayers[index].flags |= MENU_SCREEN_REMOVAL_PENDING;
            } else {
                g_adFrontendScreenLayers[index].updateFrameCount--;
            }
        }
    }
}

void InitializeMenuFadeTransition(void) {
    u64 randomState;

    randomState = g_qwGameRandomState;
    g_nFrontendTransitionPhase = 0;
    g_nFrontendTransitionOpacity = 0;
    g_qwFrontendWipeRandomSeed = randomState;
}
