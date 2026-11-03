#ifndef XG1_MENUHOOKS_H
#define XG1_MENUHOOKS_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8005f14c */
void SkipMenuFadeTransitionHook(void *context);

/** @ghidraAddress USA: 0x80060b14 */
void SkipTransientMessageInitialization(void *context);

/** @ghidraAddress USA: 0x80060b1c */
void SkipTransientMessageCleanup(void *context);

/** @ghidraAddress USA: 0x80060e98 */
void SkipFrontendStartupCleanup(void *context);

/** @ghidraAddress USA: 0x80070944 */
void SkipPakOperationLayerInitialization(void *context);

/** @ghidraAddress USA: 0x8007094c */
void SkipPakOperationLayerCleanup(void *context);

/** @ghidraAddress USA: 0x80070b40 */
void SkipPakOperationLayerRendering(void *context, s32 focused);

#endif
