#ifndef XG1_LIGHTING_H
#define XG1_LIGHTING_H

#include "gbi.h"

typedef struct PairedLightingState PairedLightingState;

struct PairedLightingState {
    Lights7 lightSets[2];
    s32 ambientPlaneIndex;
    u8 unrecoveredLightBookkeeping[4]; /* +0xf4 */
    s32 lightCounts[2];
};

/** @ghidraAddress USA: 0x8004e420 */
void InitializeSevenDirectionalLights(Lights7 *lights);

/** @ghidraAddress USA: 0x8004e2d8 */
void InitializePairedLightSets(PairedLightingState *state);

#endif
