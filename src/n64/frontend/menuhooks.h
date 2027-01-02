#ifndef XG1_MENUHOOKS_H
#define XG1_MENUHOOKS_H

/**
 * @file
 * Empty lifecycle callbacks that fill unused slots of menu screen descriptors.
 */

#include "ultratypes.h"

/**
 * Empty release callback of the fade screen descriptor.
 * @param context Controller input array passed by the screen stack; not read.
 * @ghidraAddress USA: 0x8005f14c
 */
void SkipMenuFadeTransitionHook(void *context);

/**
 * Empty initialisation callback of the transient localised text banner screen.
 * @param context Controller input array passed by the screen stack; not read.
 * @ghidraAddress USA: 0x80060b14
 */
void SkipTransientMessageInitialization(void *context);

/**
 * Empty release callback of the transient localised text banner screen.
 * @param context Controller input array passed by the screen stack; not read.
 * @ghidraAddress USA: 0x80060b1c
 */
void SkipTransientMessageCleanup(void *context);

/**
 * Empty release callback of the frontend startup screen.
 * @param context Controller input array passed by the screen stack; not read.
 * @ghidraAddress USA: 0x80060e98
 */
void SkipFrontendStartupCleanup(void *context);

/**
 * Empty initialisation callback of the Controller Pak operation screen.
 * @param context Controller input array passed by the screen stack; not read.
 * @ghidraAddress USA: 0x80070944
 */
void SkipPakOperationLayerInitialization(void *context);

/**
 * Empty release callback of the Controller Pak operation screen.
 * @param context Controller input array passed by the screen stack; not read.
 * @ghidraAddress USA: 0x8007094c
 */
void SkipPakOperationLayerCleanup(void *context);

/**
 * Empty render callback of the Controller Pak operation screen.
 * @param context Controller input array passed by the screen stack; not read.
 * @param focused Focus flag of the layer; not read.
 * @ghidraAddress USA: 0x80070b40
 */
void SkipPakOperationLayerRendering(void *context, s32 focused);

#endif
