#ifndef XG1_SEGMENTCOLLISION_DRAFT_H
#define XG1_SEGMENTCOLLISION_DRAFT_H

#include "trackcollisiongeometry.h"
#include "vector.h"

/** @ghidraAddress USA: 0x80106ef4 */
extern s32 g_nTrackSegmentTriangleListCalls;
/** @ghidraAddress USA: 0x800afb14 */
s32 ResolveSegmentAgainstTrackTriangleList(
    u16 *stream, f32 position[3], f32 end[3], s32 wordCount, f32 normalSum[3]);

#endif
