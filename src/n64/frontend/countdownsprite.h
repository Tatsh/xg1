#ifndef XG1_N64_COUNTDOWNSPRITE_H
#define XG1_N64_COUNTDOWNSPRITE_H

/**
 * @file
 * Drawing of the fading and scaling CI8 countdown images.
 */

#include "ultratypes.h"

/**
 * Draw one centred CI8 countdown image with its original fade and scale animation.
 * Offsets below -90 return without reading the texture table or writing graphics commands.
 * Negative offsets enlarge the image by their absolute value; nonnegative offsets use normal
 * size. Opacity falls by 8.5 per tick away from zero and is clamped only at zero. Each draw
 * emits palette and bitmap uploads and appends a clipped rectangle with texture increments.
 * Bitmap uploads use the SDK load-block length cap; all 256 palette entries are loaded.
 * Rectangle edges narrow to signed 16-bit quarter-pixels before the zero clamp and RDP packing.
 * @param textureIndex Valid index in the current race HUD texture table.
 * @param tickOffset Signed simulation-tick offset from this image's central animation time.
 * @param x Horizontal image centre, in screen pixels.
 * @param y Vertical image centre, in screen pixels.
 * @pre The texture descriptor and its palette and pixels are readable. The graphics cursor has
 * space for all 19 generated commands. Coordinate scaling and float-to-integer conversion must
 * fit signed 32-bit arithmetic.
 * @ghidraAddress USA: 0x800bc720
 */
void DrawAnimatedCountdownSprite(s32 textureIndex, s32 tickOffset, s32 x, s32 y);

#endif
