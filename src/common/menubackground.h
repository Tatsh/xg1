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
