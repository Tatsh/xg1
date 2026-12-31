#include "n64/frontend/localizedbanner.h"
#include "n64/frontend/menu.h"
#include "n64/frontend/menufade.h"
#include "n64/frontend/vehicleselectionupdate.h"

#define XG1_MENU_SCREEN_PRESENT_DEFINITION extern __inline__
#include "n64/frontend/menuscreenpresent.c"
#undef XG1_MENU_SCREEN_PRESENT_DEFINITION

void StartAnimatedLocalizedTextBanner(
    s32 text, s32 focus, u8 fromRed, u8 fromGreen, u8 fromBlue, u8 toRed, u8 toGreen, u8 toBlue) {
    if (IsMenuScreenPresent(g_apfnTransientInterfaceMessageCallbacks)) {
        return;
    }
    g_nLocalizedTextBannerTextId = text;
    g_flLocalizedTextBannerPhase = 0;
    g_bLocalizedTextBannerFromRed = fromRed;
    g_bLocalizedTextBannerFromGreen = fromGreen;
    g_bLocalizedTextBannerFromBlue = fromBlue;
    g_bLocalizedTextBannerToRed = toRed;
    g_bLocalizedTextBannerToGreen = toGreen;
    g_bLocalizedTextBannerToBlue = toBlue;
    InsertMenuScreen((MenuScreenDescriptor *)g_apfnTransientInterfaceMessageCallbacks,
                     MENU_FADE_AFTER_CURRENT,
                     focus != 0);
}
