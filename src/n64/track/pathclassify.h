#ifndef XG1_N64_PATHCLASSIFY_H
#define XG1_N64_PATHCLASSIFY_H

/**
 * @file
 * Classification of a position before, within, or after a track-path segment.
 */

#include "n64/track/trackpath.h"

/**
 * Classify a position before, within, or after a segment using successive node frames.
 * At each endpoint, scale the signed packed up vector by 1/4096 and form a side axis from
 * its cross product with the following integer node displacement. The side/up cross product
 * supplies an unnormalised forward axis. Each cross product substitutes (1, 0, 0) for an
 * exactly zero result. A negative first-plane projection returns before testing the second.
 * Degenerate frames follow the cross-product fallback instead of a geometric limit.
 * @param position Readable world position with three float components.
 * @param first First readable 28-byte path node.
 * @param second Second readable 28-byte path node.
 * @param third Third readable path node establishing the second endpoint's forward vector.
 * The third node is read only when the first-plane projection is not negative.
 * @return Negative one for a negative first-plane projection. Otherwise, return positive one
 * for a positive second-plane projection, or zero for all other cases. Equality and unordered
 * projections do not trigger their corresponding before or after test.
 * @pre Position, first, and second are readable. Integer node displacements fit signed 32-bit
 * arithmetic. Inputs are never modified and may overlap. Floating-point status changes follow
 * the platform arithmetic.
 * @ghidraAddress USA: 0x800a54d0
 */
s32 ClassifyPointAlongTrackSegment(f32 *position,
                                   TrackPathNodeCandidate *first,
                                   TrackPathNodeCandidate *second,
                                   TrackPathNodeCandidate *third);

#endif
