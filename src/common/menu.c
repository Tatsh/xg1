#include "menu.h"

void *GetCurrentMenuScreen(void) {
    if (g_nExecutingFrontendScreenLayerIndex >= 0) {
        return g_adFrontendScreenLayers[g_nExecutingFrontendScreenLayerIndex].descriptor;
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
