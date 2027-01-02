#ifndef XG1_FRONTENDSTARTUP_H
#define XG1_FRONTENDSTARTUP_H

/**
 * @file
 * Frontend startup stages, the startup message, and the location of the runtime overlay.
 */

#include "n64/frontend/menu.h"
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

/** Styled-text format for the centered startup message, `mzphcgrs`.
 * @ghidraAddress USA: 0x8004c078
 */
extern const char g_szFrontendStartupMessageFormat[];

/** ROM offset of the compressed frontend runtime overlay.
 * @ghidraAddress USA: 0x8004b898
 */
extern const u32 kSecondaryRuntimeCompressedRomOffset;

/** Runtime overlay destination, invalidated before executing loaded code.
 * @ghidraAddress USA: 0x8009b898
 */
extern u32 g_adSecondaryRuntimeImage[];

/** Linker-absolute byte count of the runtime overlay image, used for I-cache invalidation.
 * Its address encodes the value; no object is read.
 */
extern u8 g_abSecondaryRuntimeImageSize[];

/** Reset the startup-stage counter to zero.
 * @param context Unused frontend lifecycle context; may be null.
 * @ghidraAddress USA: 0x80060e88
 */
void InitializeFrontendStartupStages(void *context);

/** Render the localized startup message inside the 320 by 240 menu viewport.
 * @pre The font renderer and display-list cursor are initialized.
 * @ghidraAddress USA: 0x80061060
 */
void RenderFrontendStartupMessage(void);

/** Increment the startup stage after a frontend completion notification.
 * @param context Unused notification context; may be null.
 * @param result Unused notification result; advancement is unconditional.
 * @pre Incrementing the signed stage counter remains representable.
 * @ghidraAddress USA: 0x8006110c
 */
void AdvanceStartupMenuStage(void *context, s32 result);

/** Advance the frontend startup sequence when its screen is active.
 * Begin accessory scanning, check save capacity, load any existing save, install the runtime
 * overlay, then start presentation music and request the playlist screen. Missing usable Pak
 * ports skip the corresponding asynchronous operation. The overlay is loaded only after the
 * fade screen is gone, then both caches are synchronised before the next stage.
 * @param context Opaque frontend context forwarded to Pak completion callbacks.
 * @param active Nonzero while this startup screen is being updated.
 * @pre Menu, Pak, resource loading, and music services are initialised. The overlay destination
 * spans the full runtime image, and the compressed ROM resource expands to that image size.
 * @ghidraAddress USA: 0x80060ea0
 */
void UpdateFrontendStartupStages(void *context, s32 active);

#endif
