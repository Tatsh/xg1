#include "menu.h"

#include "random.h"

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

void RequestMenuScreenClose(void *descriptor) {
    u32 index;

    for (index = 0; index < (u32)g_nMenuScreenCount; index++) {
        if (g_adFrontendScreenLayers[index].descriptor == descriptor) {
            g_adFrontendScreenLayers[index].flags |= MENU_SCREEN_CLOSE_REQUESTED;
            g_adFrontendScreenLayers[index].updateFrameCount = MENU_SCREEN_CLOSE_DELAY_FRAMES;
        }
    }
}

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

s32 IsMenuScreenPresent(void *descriptor) {
    u32 index;

    for (index = 0; index < (u32)g_nMenuScreenCount; index++) {
        if (g_adFrontendScreenLayers[index].descriptor == descriptor) {
            return 1;
        }
    }
    return 0;
}

void InitializeMenuFadeTransition(void) {
    u64 randomState;

    randomState = g_qwGameRandomState;
    g_nFrontendTransitionPhase = 0;
    g_nFrontendTransitionOpacity = 0;
    g_qwFrontendWipeRandomSeed = randomState;
}

void *GetCurrentMenuScreen(void) {
    if (g_nExecutingFrontendScreenLayerIndex >= 0) {
        return g_adFrontendScreenLayers[g_nExecutingFrontendScreenLayerIndex].descriptor;
    }
    return 0;
}

void *GetFocusedMenuScreen(void) {
    if (g_nFocusedFrontendScreenLayerIndex >= 0) {
        if ((u32)g_nFocusedFrontendScreenLayerIndex < (u32)g_nMenuScreenCount) {
            return g_adFrontendScreenLayers[g_nFocusedFrontendScreenLayerIndex].descriptor;
        }
    }
    return 0;
}

void SetMenuTransitionParameters(
    s32 openingStyle, s32 openingStep, s32 closingStyle, s32 closingStep, u32 color) {
    g_nNextFrontendTransitionOpeningStyle = openingStyle;
    g_nNextFrontendTransitionOpeningStep = openingStep;
    g_nNextFrontendTransitionClosingStyle = closingStyle;
    g_nNextFrontendTransitionClosingStep = closingStep;
    g_dwNextFrontendTransitionColor = color;
}

u32 GetMenuLocalizationIdentifier(void) {
    return g_dwMenuLocalizationIdentifier;
}

s32 GetMenuScreenCount(void) {
    return g_nMenuScreenCount;
}
