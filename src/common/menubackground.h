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

/** @ghidraAddress USA: 0x800f0700 */
void InitializeProceduralPointOscillator(ProceduralPointOscillator *point, f32 speed);

/** @ghidraAddress USA: 0x800f0874 */
void AdvanceProceduralPointOscillator(ProceduralPointOscillator *point);

/** @ghidraAddress USA: 0x800f09fc */
void InitializeAnimatedTriangleState(AnimatedTriangleState *state);

/** @ghidraAddress USA: 0x800f0f74 */
void ReleaseProceduralMenuBackground(void);

#endif
