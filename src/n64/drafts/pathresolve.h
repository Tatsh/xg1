#ifndef XG1_N64_DRAFTS_PATHRESOLVE_H
#define XG1_N64_DRAFTS_PATHRESOLVE_H

#include "n64/pathframe.h"

/** Missing-node, transition-marker, and lap-progress values used by branch resolution. */
enum {
    PATH_PROBE_MISSING_NODE = -1,      /*!< No usable node for a branch sample. */
    PATH_PROBE_TRANSITION_START = 1,   /*!< Record the current transition node. */
    PATH_PROBE_TRANSITION_END = 2,     /*!< Clear the recorded transition node. */
    PATH_PROBE_LAP_INCREMENT = 0x10000 /*!< One lap in the high half of progress. */
};

/** Vertical fallback component when the level has no path-node array. */
#define PATH_PROBE_FALLBACK_UP -0.4f
/** Initial forward component written before the no-path reverse component. */
#define PATH_PROBE_FALLBACK_FORWARD 1.0f
/** Final forward component for the no-path sample. */
#define PATH_PROBE_FALLBACK_REVERSE -1.0f

/**
 * Resolve both tracked branches around a position and select the nearer interpolated frame.
 * The initial active branch updates transition markers. Both walks adjust lap progress;
 * the return value records only the last lap crossing during the alternate branch walk.
 * Without path nodes, initialise the original fallback fields and return zero. The original
 * fallback writes sampleDirections[0] twice and does not initialise sampleDirections[1].
 * With path nodes, copy the selected up-vector record before writing output components,
 * including when output overlaps probe storage.
 * @param probe Writable complete 0xa4-byte N64 path probe; activeSample is zero or one.
 * @param position Readable world position with three float components.
 * @param upVector Writable three-float output receiving the selected interpolated up vector,
 * or (0, -0.4, 0) without path nodes.
 * @return Negative one for the last alternate-branch reverse lap crossing, positive one
 * for a forward crossing, or zero if the alternate walk does not cross a lap boundary.
 * @pre Level runtime and data root exist. With path nodes, the initial active node is valid,
 * the alternate node is valid or -1, and link traversal terminates. The original node base
 * permits the sentinel read at nodes[-1].branchLink after a failed walk. Position, level
 * data, and nodes do not overlap writable probe or output storage.
 * @ghidraAddress USA: 0x800a63cc
 */
s32 ResolveTrackPathProbeBranches(TrackPathProbeCandidate *probe, f32 *position, f32 *upVector);

/**
 * Classify a position before, within, or after a segment using successive node frames.
 * @param position Readable world position with three components.
 * @param first First readable path node.
 * @param second Second readable path node.
 * @param third Third readable path node establishing the second endpoint's forward vector.
 * @return Negative one before the first endpoint, positive one after the second endpoint,
 * or zero between the endpoint planes, including exact plane equality.
 * @ghidraAddress USA: 0x800a54d0
 */
s32 ClassifyPointAlongTrackSegment(f32 *position,
                                   TrackPathNodeCandidate *first,
                                   TrackPathNodeCandidate *second,
                                   TrackPathNodeCandidate *third);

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
