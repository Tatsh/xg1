#ifndef XG1_N64_TWOSIDEDCOLLISION_H
#define XG1_N64_TWOSIDEDCOLLISION_H

/**
 * @file
 * Two-sided crossing tests of a segment against track triangles.
 */

#include "common/vector.h"
#include "n64/track/trackcollisiongeometry.h"

/**
 * Number of nonzero-direction two-sided queries that finish triangle-list traversal.
 * @ghidraAddress USA: 0x80106ef8
 */
extern s32 g_nTrackTwoSidedTriangleListCalls;
/**
 * Test strict crossings of projected triangles without adjusting segment endpoints.
 * A crossing requires opposite nonzero signed plane distances. Touching a plane
 * at either endpoint is excluded. Accepted triangles report a hit for every kind;
 * only kinds zero, one, and three add their normals to the accumulator.
 * The original segment direction is normalised once. Split-header words are skipped.
 * A zero direction returns zero without incrementing the query counter.
 * @param stream Readable encoded halfword stream of triangle indices and split headers.
 * @param position Readable three-float start in world units.
 * @param end Readable three-float endpoint in world units.
 * @param wordCount Halfwords to consume, including headers; nonpositive skips triangles.
 * @param normalSum Writable three-float accumulator; existing values contribute to the result.
 * @return One when any projected triangle accepts a crossing, otherwise zero.
 * @pre Geometry globals and stream indices address valid relocated storage.
 * @pre Split-header runs end at valid triangle indices within the stream.
 * @pre Input vectors, output, stream, and geometry globals do not overlap.
 * @ghidraAddress USA: 0x800b090c
 */
s32 TestTwoSidedTrackTriangleCrossings(
    u16 *stream, f32 position[3], f32 end[3], s32 wordCount, f32 normalSum[3]);

#endif
