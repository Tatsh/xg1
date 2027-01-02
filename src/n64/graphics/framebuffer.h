#ifndef XG1_FRAMEBUFFER_H
#define XG1_FRAMEBUFFER_H

/**
 * @file
 * Clearing of the whole 320 by 240 frame buffer to one colour.
 */

#include "ultratypes.h"

/**
 * Append display-list commands that fill the frame buffer from (0, 0) to (319, 239) with one
 * opaque RGBA5551 colour in fill mode, then restore one-cycle mode.
 *
 * @param red The red component, from 0 to 255, reduced to five bits.
 * @param green The green component, from 0 to 255, reduced to five bits.
 * @param blue The blue component, from 0 to 255, reduced to five bits.
 * @ghidraAddress USA: 0x800519d4
 */
void ClearFramebufferToRgb(s32 red, s32 green, s32 blue);

#endif
