#ifndef XG1_N64_DRAFTS_TEXTENTRYRENDER_H
#define XG1_N64_DRAFTS_TEXTENTRYRENDER_H

#include "ultratypes.h"

/**
 * Draw the localised controller prompt, dialog surround, and keyboard entry layers.
 * Requires initialised font, menu graphics, and text-entry state. The controller port is
 * displayed as its unsigned byte value plus one. An optional second prompt argument is
 * substituted after the controller number. Full-screen layout draws text before its surround;
 * window layout draws the panel before text. Keyboard layers are always drawn last.
 * @param context Callback context forwarded unchanged to keyboard entry rendering.
 * @ghidraAddress USA: 0x800dbb88
 */
void RenderTextEntryDialog(void *context);

/** Localisation table index supplied to OpenTextEntryDialog. @ghidraAddress USA: 0x8017a9a0 */
extern u32 g_dwTextEntryPromptTextId;
/**
 * Optional zero-terminated 16-bit argument for percent-two escapes in the prompt.
 * The caller retains readable storage throughout the dialog lifetime.
 * @ghidraAddress USA: 0x8017a9b8
 */
extern const u16 *g_pTextEntryPromptArgument;
/**
 * Shadow, alignment, region, height, RGB, alpha, and wide-text commands, in that order.
 * @ghidraAddress USA: 0x8009e118
 */
extern const char g_szTextEntryFullScreenPromptFormat[8];
/**
 * Shadow, region, height, alignment, RGB, alpha, and wide-text commands for window layout.
 * @ghidraAddress USA: 0x8009e120
 */
extern const char g_szTextEntryWindowPromptFormat[8];

#endif
