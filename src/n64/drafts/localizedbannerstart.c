#include "n64/drafts/localizedbanner.h"
#include "n64/drafts/menufade.h"
#include "n64/drafts/vehicleselectionupdate.h"
#include "n64/menu.h"

void StartAnimatedLocalizedTextBanner(
    s32 text, s32 focus, u8 fromRed, u8 fromGreen, u8 fromBlue, u8 toRed, u8 toGreen, u8 toBlue) {
    u32 count;
    u32 index;
    s32 present;
    MenuScreenLayer *layer;
    void *screen;

    count = g_nMenuScreenCount;
    index = 0;
    screen = g_apfnTransientInterfaceMessageCallbacks;
    if (count != 0) {
        present = 1;
        layer = g_adFrontendScreenLayers;
        do {
            if (layer->descriptor == screen) {
                goto found;
            }
            index++;
            layer++;
        } while (index < count);
    }
    present = 0;

found:
    if (present) {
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
