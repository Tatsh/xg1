#ifndef XG1_N64_RACEMODERENDER_H
#define XG1_N64_RACEMODERENDER_H

/**
 * @file
 * Renderer of the race-mode selection screen.
 */

#include "ultratypes.h"

/** Double-precision scale from signed 16.16 title coordinates to pixels.
 * @ghidraAddress USA: 0x8009e1e8
 */
extern const f64 g_dRaceModeTitleFixedToFloatScale;

/**
 * Render race-mode selection decorations, scrolling text, and menu entry layers.
 * Allocate one matrix from the current menu frame before background playback.
 * Draw the heading at its signed 16.16 vertical offset and four decorative sprites.
 * Nonnegative scroll offsets enable the corresponding text strip; negative and
 * unordered offsets omit the strip. Text layout reads offsets again after localisation.
 * Select noise colour dithering for entry rendering, then restore magic-square dithering.
 * @param context Opaque context forwarded unchanged to menu entry render callbacks.
 * @pre Menu graphics, sprite resources, localisation, and font rendering are initialised.
 * Current frame has capacity for the matrix and geometry allocated by render helpers.
 * The display-list cursor has sufficient writable space for all generated commands.
 * Enabled scroll offsets must convert to signed 32-bit coordinates without overflow.
 * @ghidraAddress USA: 0x800dda60
 */
void RenderRaceModeSelectionMenu(void *context);

#endif
