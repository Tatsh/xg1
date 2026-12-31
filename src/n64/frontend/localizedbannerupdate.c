#include "n64/frontend/menu.h"

#define XG1_MENU_SCREEN_CURRENT_DEFINITION extern __inline__
#include "n64/frontend/menuscreencurrent.c"
#undef XG1_MENU_SCREEN_CURRENT_DEFINITION

#define XG1_MENU_SCREEN_CLOSE_DEFINITION extern __inline__
#include "n64/frontend/menuscreenclose.c"
#undef XG1_MENU_SCREEN_CLOSE_DEFINITION

void UpdateAnimatedLocalizedTextBanner(void) {
    f32 phase;

    phase = g_flLocalizedTextBannerPhase + g_dLocalizedTextBannerPhaseStep;
    g_flLocalizedTextBannerPhase = phase;
    if (phase >= g_flLocalizedTextBannerClosePhase) {
        RequestMenuScreenClose(GetCurrentMenuScreen());
    }
}
