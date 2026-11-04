#ifndef XG1_MENUBACKGROUND_H
#define XG1_MENUBACKGROUND_H

#include "ultratypes.h"

typedef struct {
    f32 position[2];
    f32 phase[2][2];
    f32 modulationPhase[2][2];
    f32 modulationRate[2][2];
    f32 speed;
} ProceduralPointOscillator;

typedef struct {
    ProceduralPointOscillator center;
    ProceduralPointOscillator vertices[3];
    s32 colorPhase;
} AnimatedTriangleState;

#define ANIMATED_TRIANGLE_COLOR_PERIOD 512U

enum {
    PROCEDURAL_MENU_TEXTURE_WIDTH = 64,
    PROCEDURAL_MENU_TEXTURE_HEIGHT = 32,
    PROCEDURAL_MENU_TEXTURE_COUNT = 2,
    PROCEDURAL_MENU_TRIANGLE_COUNT = 3,
    PROCEDURAL_MENU_PLASMA_WAVE_COUNT = 3,
    PROCEDURAL_MENU_SCRATCH_WIDTH = 32,
    PROCEDURAL_MENU_SCRATCH_HEIGHT = 16
};

/* RDP texture image transfers require eight-byte alignment. */
typedef union {
    u8 pixels[PROCEDURAL_MENU_TEXTURE_HEIGHT][PROCEDURAL_MENU_TEXTURE_WIDTH];
    u64 forceStructureAlignment;
} ProceduralMenuTexture;

typedef struct {
    u16 paletteHandle;
    u16 overlayTextureHandle;
    s32 plasmaEnabled;
    u32 plasmaPhaseScale;
    f32 textureCoordinateScale;
    AnimatedTriangleState triangles[PROCEDURAL_MENU_TRIANGLE_COUNT];
    u32 columnPhase[PROCEDURAL_MENU_PLASMA_WAVE_COUNT];
    u32 rowPhase[PROCEDURAL_MENU_PLASMA_WAVE_COUNT];
    ProceduralMenuTexture textures[PROCEDURAL_MENU_TEXTURE_COUNT];
    u8 scratchPixels[PROCEDURAL_MENU_SCRATCH_HEIGHT][PROCEDURAL_MENU_SCRATCH_WIDTH];
} ProceduralMenuBackground;

/** @ghidraAddress USA: 0x8017abf8 */
extern u16 g_wProceduralMenuBackgroundHandle;

/** @ghidraAddress USA: 0x800f0700 */
void InitializeProceduralPointOscillator(ProceduralPointOscillator *point, f32 speed);

/** @ghidraAddress USA: 0x800f0874 */
void AdvanceProceduralPointOscillator(ProceduralPointOscillator *point);

/** @ghidraAddress USA: 0x800f09fc */
void InitializeAnimatedTriangleState(AnimatedTriangleState *state);

/** @ghidraAddress USA: 0x800f0a64 */
void UpdateAnimatedTriangleState(AnimatedTriangleState *state);

/** @ghidraAddress USA: 0x800f11a0 */
void UpdateProceduralMenuTexture(void);

/** @ghidraAddress USA: 0x800f14f0 */
void RenderProceduralMenuBackground(s32 red, s32 green, s32 blue, s32 opacity);

/** @ghidraAddress USA: 0x800f1af8 */
void DrawMenuBackgroundOverlayTexture(s32 opacity);

/** @ghidraAddress USA: 0x800f1d70 */
void DrawAnimatedMenuBackground(s32 red, s32 green, s32 blue, s32 opacity);

/** @ghidraAddress USA: 0x800f0f74 */
void ReleaseProceduralMenuBackground(void);

#endif
