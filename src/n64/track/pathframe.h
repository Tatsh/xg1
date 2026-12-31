#ifndef XG1_PATHFRAME_H
#define XG1_PATHFRAME_H

#include "common/vector.h"
#include "n64/track/trackpath.h"

enum { TRACK_PATH_BRANCH_ATTRIBUTE_SHIFT = 11 };

#define TRACK_PATH_PROGRESS_LAP_MASK 0xffff0000U

/** @ghidraAddress USA: 0x8009bb64 */
extern const f32 g_flTrackPathUpVectorScale;
/** @ghidraAddress USA: 0x8009bb68 */
extern const f32 g_flTrackPathSideAverageScale;
/** @ghidraAddress USA: 0x8009bb6c */
extern const f32 g_flTrackPathSideWidthScale;
/** @ghidraAddress USA: 0x8009bb70 */
extern const f32 g_flTrackPathTerminalProgress;

/** @ghidraAddress USA: 0x800a5760 */
void InterpolateTrackPathProbeFrame(TrackPathProbeCandidate *probe,
                                    f32 position[3],
                                    TrackPathNodeCandidate *first,
                                    TrackPathNodeCandidate *second,
                                    TrackPathNodeCandidate *third,
                                    s32 sample);

#endif
