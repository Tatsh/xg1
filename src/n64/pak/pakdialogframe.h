#ifndef XG1_N64_PAKDIALOGFRAME_H
#define XG1_N64_PAKDIALOGFRAME_H

/**
 * @file
 * Drawing of the shaded background and borders of the Controller Pak dialog.
 */

#include "ultratypes.h"

/** Draw the Controller Pak dialog's shaded background and two rectangular borders.
 * The third button's hidden flag selects an expanded or shorter frame. If the third button is
 * hidden, the second button selects between the remaining two heights. Flags are reread between
 * quad calls. Nine untextured quads use zero depth and texture extents, followed by a batch flush.
 * Vertex colours use low-byte red and high-byte alpha; the outer black border uses alpha divided
 * by two with signed truncation towards zero. The initial display-list state uses shade combining
 * and translucent surface rendering.
 * @param alpha Dialog opacity, normally 0..255. Colour packing truncates to eight alpha bits.
 * @pre Menu graphics frame, quad batch storage, projection, and command cursor are initialised.
 * The dialog descriptor array includes three buttons and its terminator. Buffers have sufficient
 * space for nine quads, automatic batch flushes, and the final explicit flush.
 * @ghidraAddress USA: 0x80073374
 */
void DrawControllerPakDialogFrame(s32 alpha);

#endif
