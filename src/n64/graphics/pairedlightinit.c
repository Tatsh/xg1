#include "n64/graphics/lighting.h"

void InitializePairedLightSets(PairedLightingState *state) {
    InitializeSevenDirectionalLights(&state->lightSets[0]);
    InitializeSevenDirectionalLights(&state->lightSets[1]);
    state->ambientPlaneIndex = 1;
    state->frameParity = 0;
    state->lightCounts[0] = NUMLIGHTS_7;
    state->lightCounts[1] = NUMLIGHTS_7;
}
