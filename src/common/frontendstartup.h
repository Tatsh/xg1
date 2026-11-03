#ifndef XG1_FRONTENDSTARTUP_H
#define XG1_FRONTENDSTARTUP_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8015c8b0 */
extern s32 g_nFrontendStartupStage;

/** @ghidraAddress USA: 0x80060e88 */
void InitializeFrontendStartupStages(void *context);

/** @ghidraAddress USA: 0x8006110c */
void AdvanceStartupMenuStage(void *context, s32 result);

#endif
