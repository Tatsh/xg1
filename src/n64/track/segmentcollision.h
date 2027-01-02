#ifndef XG1_N64_SEGMENTCOLLISION_H
#define XG1_N64_SEGMENTCOLLISION_H

/**
 * @file
 * Resolution of a segment against one-sided track collision triangles.
 */

#include "common/vector.h"
#include "n64/track/trackcollisiongeometry.h"

/**
 * Number of nonzero-direction segment queries that finish triangle-list traversal.
 * @ghidraAddress USA: 0x80106ef4
 */
extern s32 g_nTrackSegmentTriangleListCalls;
/**
 * Adjust a segment start to one-sided triangle crossings and accumulate normals.
 * The original start-to-end direction is normalised once. Each successful crossing
 * replaces the start position; subsequent triangles use the adjusted start and the
 * original direction. Split-header halfwords are skipped before triangle indices.
 * A zero direction returns zero without incrementing the query counter.
 * @param stream Readable encoded halfword stream of triangle indices and split headers.
 * @param position Writable three-float start in world units.
 * @param end Readable three-float endpoint in world units.
 * @param wordCount Halfwords to consume, including split headers; nonpositive skips triangles.
 * @param normalSum Writable three-float normal accumulator; existing values are preserved.
 * @return One when at least one projected triangle accepts a crossing, otherwise zero.
 * @pre Global geometry tables and stream indices address valid relocated storage.
 * @pre Split-header runs end at a valid triangle index within the stream.
 * @pre Input vectors, normal output, stream, and geometry globals do not overlap.
 * @ghidraAddress USA: 0x800afb14
 */
s32 ResolveSegmentAgainstTrackTriangleList(
    u16 *stream, f32 position[3], f32 end[3], s32 wordCount, f32 normalSum[3]);

#endif
