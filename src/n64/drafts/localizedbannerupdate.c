#include "n64/menu.h"

void UpdateAnimatedLocalizedTextBanner(void) {
    void *descriptor;
    s32 executingIndex;
    u32 screenCount;
    u32 i;
    f32 phase;

    phase = g_flLocalizedTextBannerPhase + g_dLocalizedTextBannerPhaseStep;
    g_flLocalizedTextBannerPhase = phase;
    if (phase >= g_flLocalizedTextBannerClosePhase) {
        executingIndex = g_nExecutingFrontendScreenLayerIndex;
        if (executingIndex >= 0) {
            descriptor = g_adFrontendScreenLayers[executingIndex].descriptor;
        } else {
            descriptor = 0;
        }
        screenCount = g_nMenuScreenCount;
        for (i = 0; i < screenCount; i++) {
            if (g_adFrontendScreenLayers[i].descriptor == descriptor) {
                g_adFrontendScreenLayers[i].updateFrameCount = MENU_SCREEN_CLOSE_DELAY_FRAMES;
                g_adFrontendScreenLayers[i].flags |= MENU_SCREEN_CLOSE_REQUESTED;
            }
        }
    }
}
