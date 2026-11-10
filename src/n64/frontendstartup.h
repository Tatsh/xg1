#ifndef XG1_FRONTENDSTARTUP_H
#define XG1_FRONTENDSTARTUP_H

#include "n64/menu.h"
#include "ultratypes.h"

/** Startup-stage screen descriptor, referenced by address without a recovered full extent.
 * Its callbacks initialise and advance startup stages and draw the startup message.
 * @ghidraAddress USA: 0x80096200
 */
extern MenuScreenDescriptor g_adFrontendStartupScreen;

/** Signed startup-stage counter, reset to zero and incremented by completion callbacks.
 * @ghidraAddress USA: 0x8015c8b0
 */
extern s32 g_nFrontendStartupStage;

/** Reset the startup-stage counter to zero.
 * @param context Unused frontend lifecycle context; may be null.
 * @ghidraAddress USA: 0x80060e88
 */
void InitializeFrontendStartupStages(void *context);

/** Increment the startup stage after a frontend completion notification.
 * @param context Unused notification context; may be null.
 * @param result Unused notification result; advancement is unconditional.
 * @pre Incrementing the signed stage counter remains representable.
 * @ghidraAddress USA: 0x8006110c
 */
void AdvanceStartupMenuStage(void *context, s32 result);

#endif
