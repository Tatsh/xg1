#ifndef XG1_FRONTENDEXIT_H
#define XG1_FRONTENDEXIT_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8015c254 */
extern s32 g_nFrontendExitVisualState;

/** @ghidraAddress USA: 0x8015c258 */
extern s32 g_nFrontendExitVisualProgressFixed16;

/** @ghidraAddress USA: 0x8005e50c */
void BeginRaceInterfacePresentation(void *context, s32 result);

#endif
