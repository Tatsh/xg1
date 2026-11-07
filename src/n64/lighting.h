#ifndef XG1_LIGHTING_H
#define XG1_LIGHTING_H

#include "gbi.h"

typedef struct PairedLightingState PairedLightingState;

struct PairedLightingState {
    Lights7 lightSets[2];
    s32 ambientPlaneIndex;
    s32 frameParity; /* +0xf4 */
    s32 lightCounts[2];
};

/** @ghidraAddress USA: 0x8004e420 */
void InitializeSevenDirectionalLights(Lights7 *lights);

/** @ghidraAddress USA: 0x8004e2d8 */
void InitializePairedLightSets(PairedLightingState *state);

/**
 * Original callers pass a racer or null as unusedRacer; the callee does not read it.
 * @ghidraAddress USA: 0x800a1d9c
 */
void InterpolateTrackAmbientColorAtPosition(void *lighting, f32 x, f32 y, f32 z, void *unusedRacer);

/**
 * @stub
 * @ghidraAddress USA: 0x800a13e8
 */
void SelectStrongestLocalPointLights(PairedLightingState *lighting, f32 x, f32 y, f32 z);

#endif
