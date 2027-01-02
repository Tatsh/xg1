#ifndef XG1_COMMON_TRIANGLERASTER_H
#define XG1_COMMON_TRIANGLERASTER_H

/**
 * @file
 * Rasterisation of an animated menu triangle into a palette-index texture.
 */

#include "common/menutriangle.h"

/** Rasterise an animated triangle into a row-major palette-index image.
 * Convert half the integer width and height towards zero, then offset that centre by each centre
 * oscillator position times the corresponding dimension and one half. Vertex offsets multiply
 * the dimension times scale in single precision. Capture all three vertices before filling.
 * Initialise 32 signed-halfword left and right bounds to 32767 and minus one. Each edge orders
 * its endpoints by truncated integer Y, skips horizontal spans, and excludes its bottom row.
 * Interpolate X by repeated single-precision addition across every edge row. Only rows zero
 * through 31 update bounds; fractional X comparisons precede signed truncation and narrowing.
 * For each requested image row, fill inclusive columns from the nonnegative left bound through
 * the lesser of its right bound and width minus one. Empty spans preserve existing pixels.
 * Each output byte rereads the current signed colour phase, divides by two towards zero, and
 * narrows to eight bits. Output may overlap the triangle when the backing storage covers all
 * accesses; geometry remains captured, but overlapping writes can change later colour reads.
 * @param pixels Writable image of width times height bytes; may be null for a zero dimension.
 * @param width Image width, zero through 64 pixels.
 * @param height Image height, zero through 32 pixels.
 * @param triangle Readable complete centre, three vertex oscillators, and signed colour phase.
 * @param scale Finite vertex-offset multiplier; the centre displacement is independent of it.
 * @pre Geometry arithmetic is finite. Truncated vertex Y values, edge row differences, and
 * truncated edge X values fit signed 32 bits. Edge traversal terminates without signed overflow.
 * Image and triangle storage remain accessible throughout rasterisation. No error is returned
 * for invalid storage or dimensions outside the workspace contract.
 * @ghidraAddress USA: 0x800f0ad8
 */
void RasterizeAnimatedTriangleToTexture(
    u8 *pixels, s32 width, s32 height, AnimatedTriangleState *triangle, f32 scale);

#endif
