#include "n64/drafts/menufade.h"
#include "n64/menubackground.h"
#include "n64/resource.h"

#define MENU_BACKGROUND_PHASE_SCALE 256.0f

enum { MENU_BACKGROUND_TRIANGLE_VERTICES = 3 };

/* shortcut: Texture-loop bases and vertex registers differ; revisit expressions to match. */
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
        pixels =
            &background->textures[texture]
                 .pixels[PROCEDURAL_MENU_TEXTURE_HEIGHT - 1][PROCEDURAL_MENU_TEXTURE_WIDTH - 1];
        for (pixel = sizeof(ProceduralMenuTexture) - 1; pixel >= 0; pixel--) {
            *pixels-- = 0;
        }
    }
    first = &background->triangles[0];
    InitializeProceduralPointOscillator(&first->center, 1.0f);
    for (i = 0; i < MENU_BACKGROUND_TRIANGLE_VERTICES; i++) {
        InitializeProceduralPointOscillator(&first->vertices[i], 0.5f);
    }
    first->colorPhase = 0;
    second = &background->triangles[1];
    InitializeProceduralPointOscillator(&second->center, 1.0f);
    for (i = 0; i < MENU_BACKGROUND_TRIANGLE_VERTICES; i++) {
        InitializeProceduralPointOscillator(&second->vertices[i], 0.5f);
    }
    second->colorPhase = 0;
    third = &background->triangles[2];
    InitializeProceduralPointOscillator(&third->center, 1.0f);
    for (i = 0; i < MENU_BACKGROUND_TRIANGLE_VERTICES; i++) {
        InitializeProceduralPointOscillator(&third->vertices[i], 0.5f);
    }
    third->colorPhase = 0;
    background->columnPhase[0] = background->columnPhase[1] = background->columnPhase[2] =
        background->rowPhase[0] = background->rowPhase[1] = background->rowPhase[2] = 0;
    g_nClearFramebufferBeforeMenuDraw = 0;
}
