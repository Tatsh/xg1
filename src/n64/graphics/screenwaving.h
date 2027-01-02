#ifndef XG1_N64_SCREENWAVING_H
#define XG1_N64_SCREENWAVING_H

/**
 * @file
 * Drawing of the shared score artwork with its oscillating mesh.
 */

#include "ultratypes.h"

/** Append the shared score artwork at a screen position using an alternate display list.
 * Advance its oscillators while its last tick precedes the simulation tick. After each step,
 * a remaining lag greater than four ticks jumps directly to the current simulation tick.
 * Scale by 0.07 along X and 0.06 along Y, with zero Z scale, and translate by (x+4,y+1,0).
 * Append an alternate-list call and orthographic projection to the main stream. The alternate
 * stream receives artwork setup, perspective-correct texturing, translucent rendering,
 * white primitive colour with alpha 128, and a packed scene modelview matrix. Render the mesh
 * with opacity 255, depth testing, and alternate output, then terminate the alternate list.
 * @param x Screen X coordinate before the four-unit offset.
 * @param y Screen Y coordinate before the one-unit offset.
 * @pre The shared panel is initialised. Both command streams have sufficient writable storage.
 * A free scene matrix pair exists and g_nViewportMatrixBank is zero or one. Coordinate offsets
 * are representable as signed integers and translated coordinates fit signed 16.16 storage.
 * Tick arithmetic wraps at 32 bits. Mesh vertex banks and referenced display lists are valid.
 * Command and matrix output storage does not overlap panel or mesh vertex allocations.
 * @ghidraAddress USA: 0x801055ac
 */
void DrawScreenWavingArtwork(s32 x, s32 y);

#endif
