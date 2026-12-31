#include <stddef.h>

#include "n64/frontend/menubackground.h"
#include "n64/frontend/menufade.h"
#include "n64/resource/resource.h"

#define MENU_BACKGROUND_PHASE_SCALE 256.0f

enum {
    MENU_BACKGROUND_TRIANGLE_VERTICES = 3,
    MENU_BACKGROUND_LAST_TEXEL = offsetof(ProceduralMenuBackground, textures) +
        sizeof(ProceduralMenuTexture) - 1
};

void InitializeProceduralMenuBackground(
    s32 plasmaEnabled, f32 phaseScale, f32 textureScale, s32 paletteResource, s32 overlayResource) {
    ProceduralMenuBackground *background;
    AnimatedTriangleState *first;
    AnimatedTriangleState *second;
    AnimatedTriangleState *third;
    u8 *pixels;
    s32 texture;
    s32 pixel;
    s32 i;
    size_t offset;

    g_wProceduralMenuBackgroundHandle =
        AllocateMovableResourceHandle(sizeof(ProceduralMenuBackground));
    background = GetResourceHandlePointer(g_wProceduralMenuBackgroundHandle);
    if (paletteResource) {
        background->paletteHandle = LoadResourceWithMovableHandle(paletteResource);
    } else {
        background->paletteHandle = 0;
    }
    if (overlayResource) {
        background->overlayTextureHandle = LoadResourceWithMovableHandle(overlayResource);
    } else {
        background->overlayTextureHandle = 0;
    }
    background->plasmaEnabled = plasmaEnabled;
    background->plasmaPhaseScale = phaseScale * MENU_BACKGROUND_PHASE_SCALE;
    background->textureCoordinateScale = textureScale;
    for (texture = 0; texture < PROCEDURAL_MENU_TEXTURE_COUNT; texture++) {
        pixel = sizeof(ProceduralMenuTexture) - 1;
        pixels =
            (u8 *)background + texture * sizeof(ProceduralMenuTexture) + MENU_BACKGROUND_LAST_TEXEL;
        for (; pixel >= 0; pixel--) {
            *pixels-- = 0;
        }
    }
    first = &background->triangles[0];
    InitializeProceduralPointOscillator(&first->center, 1.0f);
    for (i = 0, offset = offsetof(AnimatedTriangleState, vertices);
         i < MENU_BACKGROUND_TRIANGLE_VERTICES;
         offset += sizeof(ProceduralPointOscillator), i++) {
        InitializeProceduralPointOscillator((ProceduralPointOscillator *)((u8 *)first + offset),
                                            0.5f);
    }
    first->colorPhase = 0;
    second = &background->triangles[1];
    InitializeProceduralPointOscillator(&second->center, 1.0f);
    for (i = 0, offset = offsetof(AnimatedTriangleState, vertices);
         i < MENU_BACKGROUND_TRIANGLE_VERTICES;
         offset += sizeof(ProceduralPointOscillator), i++) {
        InitializeProceduralPointOscillator((ProceduralPointOscillator *)((u8 *)second + offset),
                                            0.5f);
    }
    second->colorPhase = 0;
    third = &background->triangles[2];
    InitializeProceduralPointOscillator(&third->center, 1.0f);
    for (i = 0, offset = offsetof(AnimatedTriangleState, vertices);
         i < MENU_BACKGROUND_TRIANGLE_VERTICES;
         offset += sizeof(ProceduralPointOscillator), i++) {
        InitializeProceduralPointOscillator((ProceduralPointOscillator *)((u8 *)third + offset),
                                            0.5f);
    }
    third->colorPhase = 0;
    background->columnPhase[0] = background->columnPhase[1] = background->columnPhase[2] =
        background->rowPhase[0] = background->rowPhase[1] = background->rowPhase[2] = 0;
    g_nClearFramebufferBeforeMenuDraw = 0;
}
