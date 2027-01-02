#ifndef XG1_N64_PATHSELECT_H
#define XG1_N64_PATHSELECT_H

/**
 * @file
 * Selection of the nearer track-path branch of a probe.
 */

#include "n64/track/trackpath.h"

/**
 * Select the closer available branch frame, preserving the active branch on distance ties.
 * A missing branch selects the other sample. With two valid samples, a selected node whose
 * low link bits equal its index discards the alternate branch after the distance comparison.
 * @param nodes Readable path-node array addressed by valid probe indices.
 * @param probe Writable complete path probe with interpolated positions for valid samples.
 * @param position Readable world position with three float components.
 * @ghidraAddress USA: 0x800a6228
 */
void SelectNearestTrackProbeBranch(TrackPathNodeCandidate *nodes,
                                   TrackPathProbeCandidate *probe,
                                   f32 *position);

#endif
