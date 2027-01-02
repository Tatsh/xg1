#ifndef XG1_N64_POSITIONTARGETFRAME_H
#define XG1_N64_POSITIONTARGETFRAME_H

/**
 * @file
 * Fixed-point frames built from a position, a target, and an up vector.
 */

#include "n64/libultra/include/gu.h"

/** Positive X substituted when direction crossed with up is exactly zero.
 * @ghidraAddress USA: 0x8004bcc8
 */
extern const f32 g_flPositionTargetFrameRightFallbackX;
/** Positive X substituted when the first axis crossed with direction is exactly zero.
 * @ghidraAddress USA: 0x8004bccc
 */
extern const f32 g_flPositionTargetFrameUpFallbackX;
/** Scale of 65536 converting normalised matrix components to signed 16.16 units.
 * @ghidraAddress USA: 0x8004bcd0
 */
extern const f32 g_flPositionTargetFrameFixedScale;

/**
 * Build a normalised target-facing basis and compose it with the position translation.
 * Direction X and Y are target minus position; Z is position minus target.
 * The first row is direction crossed with up;
 * the second is the first row crossed with direction, and the third is direction.
 * Substitute positive X for an exactly zero first or second row, then normalise each
 * row independently. Pack the orientation as a split RSP signed 16.16 matrix and
 * multiply it by the positive position translation using guMtxCatL.
 * There is no zero-direction fallback. Coincident position and target enter division
 * by zero during normalisation. Parallel up and direction can produce repeated axes.
 * @param matrix Writable, eight-byte-aligned 64-byte output matrix.
 * @param x Position X in world units.
 * @param y Position Y in world units.
 * @param z Position Z in world units.
 * @param targetX Target X in world units.
 * @param targetY Target Y in world units.
 * @param targetZ Target Z in world units.
 * @param upX Up-vector X component.
 * @param upY Up-vector Y component.
 * @param upZ Up-vector Z component.
 * @pre Finite components and intermediate arithmetic, nonzero direction, and squared
 * lengths which neither underflow to zero after fallback nor overflow. Position and
 * normalised basis components fit signed 16.16 before truncation towards zero.
 * @ghidraAddress USA: 0x80056704
 */
void BuildFixedFrameFromPositionTargetAndUp(Mtx *matrix,
                                            f32 x,
                                            f32 y,
                                            f32 z,
                                            f32 targetX,
                                            f32 targetY,
                                            f32 targetZ,
                                            f32 upX,
                                            f32 upY,
                                            f32 upZ);

#endif
