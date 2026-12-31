#include "n64/frontend/menubackground.h"

void DrawAnimatedMenuBackground(s32 red, s32 green, s32 blue, s32 opacity) {
    UpdateProceduralMenuTexture();
    RenderProceduralMenuBackground(red, green, blue, opacity);
    DrawMenuBackgroundOverlayTexture(opacity / 2);
}
