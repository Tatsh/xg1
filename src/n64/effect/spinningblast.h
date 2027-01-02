#ifndef XG1_N64_SPINNINGBLAST_H
#define XG1_N64_SPINNINGBLAST_H

/**
 * @file
 * Shell geometry, constants, and the renderer of the spinning area blast.
 */

#include "n64/effect/areaexplosion.h"

/**
 * Y component of the up vector in the camera-facing halo orientation.
 * @ghidraAddress USA: 0x8009c8b8
 */
#define SPINNING_BLAST_HALO_UP_Y 1.0f
/**
 * Degrees of shell rotation about Y per unit of expansion weight, negated.
 * @ghidraAddress USA: 0x8009c8bc
 */
#define SPINNING_BLAST_ROTATION_SCALE (1.0f / 16.0f)
/**
 * Y component of the up vector in the camera-facing shell orientation.
 * @ghidraAddress USA: 0x8009c8c0
 */
#define SPINNING_BLAST_SHELL_UP_Y 1.0f

/**
 * Outer shell geometry drawn last by the spinning blast renderer.
 * @ghidraAddress USA: 0x8013dff8
 */
extern Gfx g_adSpinningAreaBlastShell[28];

/**
 * Draw the spinning blast shell and its optional halo into the alternate display list.
 * Record the list start, and while the shell is unfinished, load the scrolled explosion texture
 * and the reflection for the bank. Outside the reduced race mode and below the reduced local
 * player count, draw a halo at twice the radius and a detail layer at twice the shell opacity,
 * clamped to 255. Draw the shell model rotated by the expansion weight and scaled by the radius,
 * facing the camera about the vertical axis, then the outer shell. End the list in every case.
 * @param camera Readable camera supplying the eye, target, and up vectors.
 * @param effect Writable area explosion; the display-list start and reflection are written.
 * @param bufferIndex Graphics bank for the reflection and scene matrices.
 * @ghidraAddress USA: 0x800b9244
 */
void RenderSpinningAreaBlast(RacerCameraState *camera, AreaExplosion *effect, s32 bufferIndex);

#endif
