#ifndef XG1_COMMON_TRIANGLENORMAL_H
#define XG1_COMMON_TRIANGLENORMAL_H

/**
 * @file
 * Unit normal of a triangle with signed sixteen-bit vertex coordinates.
 */

#include "common/libultra/include/ultratypes.h"

/**
 * Calculate the normal of a triangle whose coordinates are signed sixteen-bit integers.
 * Convert the two edges from first to second and first to third to floats, take their cross
 * product, and normalise it. Coincident vertex pairs return before writing the output.
 * Distinct collinear vertices still enter normalisation and do not produce a finite unit vector.
 * @param first Three readable signed coordinates of the first vertex.
 * @param second Three readable signed coordinates of the second vertex.
 * @param third Three readable signed coordinates of the third vertex.
 * @param normal Three writable float components receiving the normal.
 * @return Zero when any two vertices coincide; otherwise one after normalisation.
 * @pre Input pointers address at least three halfwords. Output storage is float-aligned.
 * Noncollinear vertices are required for a finite unit normal.
 * @ghidraAddress USA: 0x80055a18
 */
s32 ComputeShortTriangleUnitNormal(const s16 first[3],
                                   const s16 second[3],
                                   const s16 third[3],
                                   f32 normal[3]);

#endif
