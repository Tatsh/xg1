#ifndef XG1_TWOSIDEDCOLLISION_DRAFT_H
#define XG1_TWOSIDEDCOLLISION_DRAFT_H

#include "trackcollisiongeometry.h"
#include "vector.h"

/** @ghidraAddress USA: 0x80106ef8 */
extern s32 g_nTrackTwoSidedTriangleListCalls;
/** @ghidraAddress USA: 0x800b090c */
s32 TestTwoSidedTrackTriangleCrossings(
    u16 *stream, f32 position[3], f32 end[3], s32 wordCount, f32 normalSum[3]);

#endif
