#include "menubackground.h"

void InitializeAnimatedTriangleState(AnimatedTriangleState *state) {
    s32 i;

    InitializeProceduralPointOscillator(&state->center, 1.0f);
    for (i = 0; i < 3; i++) {
        InitializeProceduralPointOscillator(&state->vertices[i], 0.5f);
    }
    state->colorPhase = 0;
}
