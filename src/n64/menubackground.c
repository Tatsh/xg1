#include "menubackground.h"

#include "resource.h"

void ReleaseProceduralMenuBackground(void) {
    ProceduralMenuBackground *background;

    if (g_wProceduralMenuBackgroundHandle) {
        background = GetResourceHandlePointer(g_wProceduralMenuBackgroundHandle);
        if (background->paletteHandle) {
            FreeMovableResourceHandle(background->paletteHandle);
        }
        if (background->overlayTextureHandle) {
            FreeMovableResourceHandle(background->overlayTextureHandle);
        }
        FreeMovableResourceHandle(g_wProceduralMenuBackgroundHandle);
        g_wProceduralMenuBackgroundHandle = 0;
    }
}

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

void UpdateAnimatedTriangleState(AnimatedTriangleState *state) {
    s32 i;

    AdvanceProceduralPointOscillator(&state->center);
    for (i = 0; i < 3; i++) {
        AdvanceProceduralPointOscillator(&state->vertices[i]);
    }
    state->colorPhase = (s32)((u32)state->colorPhase + 1);
    if (state->colorPhase >= (s32)ANIMATED_TRIANGLE_COLOR_PERIOD) {
        state->colorPhase = (s32)((u32)state->colorPhase - ANIMATED_TRIANGLE_COLOR_PERIOD);
    }
}
