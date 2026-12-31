#include "n64/graphics/viewoverlay.h"

void SetCameraViewOverlayColor(s32 red, s32 green, s32 blue, s32 opacity) {
    g_bViewportAccumulatedFlashRed = red;
    g_bViewportAccumulatedFlashGreen = green;
    g_bViewportAccumulatedFlashBlue = blue;
    g_nViewportAccumulatedFlashOpacity = opacity;
}
