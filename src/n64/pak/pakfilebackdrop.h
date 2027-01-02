#ifndef XG1_N64_PAKFILEBACKDROP_H
#define XG1_N64_PAKFILEBACKDROP_H

/**
 * @file
 * Drawing of the gradient backdrop of the Controller Pak file-manager screen.
 */

#include "ultratypes.h"

/**
 * Draw four black gradient quads across the 320 by 240 pixel Controller Pak file-manager screen.
 * Quads meet at (160, 64), with full opacity at the shared centre and half opacity at the bottom
 * centre. Other corners use seven eighths of opacity. Signed divisions truncate towards zero;
 * colour packing retains eight alpha bits. The sevenfold product wraps to signed 32 bits.
 * Shade combining and translucent surface rendering persist after the call. Alpha dithering
 * changes to the inverted pattern during drawing and to noise after the explicit batch flush.
 * Existing batch entries and texture metadata are preserved until batching flushes them.
 * @param opacity Fade opacity, normally zero through 255.
 * @pre Menu graphics frame, quad storage, projection, and command cursor are initialised.
 * Buffers have sufficient capacity for four quads, automatic flushes, and the final flush.
 * @ghidraAddress USA: 0x80073800
 */
void DrawControllerPakFileManagerBackdrop(s32 opacity);

#endif
