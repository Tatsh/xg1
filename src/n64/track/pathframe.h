#ifndef XG1_PATHFRAME_H
#define XG1_PATHFRAME_H

/**
 * @file
 * Interpolation of a track-path probe sample between two path nodes.
 */

#include "common/vector.h"
#include "n64/track/trackpath.h"

/** Shift applied to node branch attributes before they are stored in a probe. */
enum {
    TRACK_PATH_BRANCH_ATTRIBUTE_SHIFT = 11 /*!< Right shift of TrackPathNodeCandidate attributes. */
};

/** Lap-count half of a probe progress word, retained when within-lap progress changes. */
#define TRACK_PATH_PROGRESS_LAP_MASK 0xffff0000U

/** Scale from stored node up vectors to world units, 1/4096. @ghidraAddress USA: 0x8009bb64 */
extern const f32 g_flTrackPathUpVectorScale;
/** Weight of each node side vector in their average, 0.5. @ghidraAddress USA: 0x8009bb68 */
extern const f32 g_flTrackPathSideAverageScale;
/** Scale from packed node side widths to world units, 16. @ghidraAddress USA: 0x8009bb6c */
extern const f32 g_flTrackPathSideWidthScale;
/**
 * Within-lap progress of the lap end, 65535, used when the second node has zero progress.
 *
 * @ghidraAddress USA: 0x8009bb70
 */
extern const f32 g_flTrackPathTerminalProgress;

/**
 * Locate a position between two path nodes and write one interpolated probe sample.
 * Build an orthonormal frame at the first and second nodes, find the fraction along the segment
 * where the position crosses between the two forward planes, and interpolate the sample position,
 * up vector, lateral and forward directions, side widths, and within-lap progress. The lap half of
 * the probe progress is preserved.
 *
 * @param probe Receives sample fields at index @p sample, the side widths, and the progress.
 * @param position World position to locate.
 * @param first Node at the start of the segment.
 * @param second Node at the end of the segment.
 * @param third Node after @p second, used for the frame at @p second.
 * @param sample Probe sample index to write, 0 or 1.
 * @ghidraAddress USA: 0x800a5760
 */
void InterpolateTrackPathProbeFrame(TrackPathProbeCandidate *probe,
                                    f32 position[3],
                                    TrackPathNodeCandidate *first,
                                    TrackPathNodeCandidate *second,
                                    TrackPathNodeCandidate *third,
                                    s32 sample);

#endif
