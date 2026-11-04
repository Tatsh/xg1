#ifndef XG1_LIGHTING_H
#define XG1_LIGHTING_H

#include "gbi.h"

typedef struct PairedLightingState PairedLightingState;

/** @ghidraAddress USA: 0x8004e420 */
void InitializeSevenDirectionalLights(Lights7 *lights);

/** @ghidraAddress USA: 0x8004e2d8 */
void InitializePairedLightSets(PairedLightingState *state);

#endif
