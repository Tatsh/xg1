#include "menubackground.h"

void DrawAnimatedMenuBackground(s32 red, s32 green, s32 blue, s32 opacity) {
    UpdateProceduralMenuTexture();
    RenderProceduralMenuBackground(red, green, blue, opacity);
    DrawMenuBackgroundOverlayTexture(opacity / 2);
}

void InitializeAnimatedTriangleState(AnimatedTriangleState *state) {
    s32 i;

    InitializeProceduralPointOscillator(&state->center, 1.0f);
    for (i = 0; i < 3; i++) {
        InitializeProceduralPointOscillator(&state->vertices[i], 0.5f);
    }
    state->colorPhase = 0;
}
