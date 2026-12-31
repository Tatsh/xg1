#include "n64/track/pathresolve.h"

#include "n64/resource/levelresources.h"
#include "n64/track/pathselect.h"

typedef struct {
    f32 values[3];
} PathProbeVector;

static __inline__ s32 NextPathNode(const TrackPathNodeCandidate *nodes, s32 current) {
    if (nodes[current].branchLink == PATH_LINK_END) {
        return PATH_PROBE_MISSING_NODE;
    }
    if (nodes[current + 1].branchLink == PATH_LINK_END) {
        return current + 1;
    }
    return nodes[current + 1].branchLink & PATH_LINK_END ?
               nodes[current + 1].branchLink & PATH_LINK_INDEX_MASK :
               current + 1;
}

static __inline__ s32 PreviousPathNode(const TrackPathNodeCandidate *nodes, s32 current) {
    if (nodes[current - 1].branchLink == PATH_LINK_END) {
        return PATH_PROBE_MISSING_NODE;
    }
    return nodes[current - 1].branchLink & PATH_LINK_END ?
               nodes[current - 1].branchLink & PATH_LINK_INDEX_MASK :
               current - 1;
}

s32 ResolveTrackPathProbeBranches(TrackPathProbeCandidate *probe, f32 *position, f32 *upVector) {
    TrackPathNodeCandidate *nodes = g_pLevelRuntime->dataRoot->pathNodes;
    s32 current, next, following = 0;
    s32 sample, classification, lapChange = 0;

    if (!nodes) {
        upVector[0] = 0;
        upVector[2] = 0;
        upVector[1] = PATH_PROBE_FALLBACK_UP;
        probe->nodeIndices[0] = PATH_PROBE_MISSING_NODE;
        probe->nodeIndices[1] = PATH_PROBE_MISSING_NODE;
        probe->sampleDirections[0][0] = 0;
        probe->sampleDirections[0][1] = 0;
        probe->sampleDirections[0][2] = PATH_PROBE_FALLBACK_FORWARD;
        probe->sampleDirections[0][0] = 0;
        probe->sampleDirections[0][1] = 0;
        probe->sampleDirections[0][2] = PATH_PROBE_FALLBACK_REVERSE;
        probe->sampleUpVectors[0][0] = 0;
        probe->sampleUpVectors[0][1] = PATH_PROBE_FALLBACK_UP;
        probe->sampleUpVectors[0][2] = 0;
        probe->sampleLateralDirections[0][0] = PATH_PROBE_FALLBACK_FORWARD;
        probe->sampleLateralDirections[0][1] = 0;
        probe->sampleLateralDirections[0][2] = 0;
        probe->sampleSideOffsets[0] = 0;
        probe->sampleSegmentFractions[0] = 0;
        probe->activeSample = 0;
        return 0;
    }
    sample = probe->activeSample;
    current = probe->nodeIndices[sample];
    do {
        if (nodes[current].branchLink != current &&
            probe->nodeIndices[sample ^ 1] == PATH_PROBE_MISSING_NODE) {
            probe->nodeIndices[sample ^ 1] = nodes[current].branchLink;
        }
        next = NextPathNode(nodes, current);
        if (next == PATH_PROBE_MISSING_NODE) {
            current = PATH_PROBE_MISSING_NODE;
            break;
        }
        following = NextPathNode(nodes, next);
        if (following == PATH_PROBE_MISSING_NODE) {
            current = PATH_PROBE_MISSING_NODE;
            break;
        }
        classification = ClassifyPointAlongTrackSegment(
            position, &nodes[current], &nodes[next], &nodes[following]);
        if (nodes[current].branchAttributes & PATH_PROBE_TRANSITION_START) {
            probe->transitionNodeIndex = current;
        }
        if (nodes[current].branchAttributes & PATH_PROBE_TRANSITION_END) {
            probe->transitionNodeIndex = PATH_PROBE_MISSING_NODE;
        }
        if (classification < 0) {
            if (!nodes[current].progress) {
                probe->progress -= PATH_PROBE_LAP_INCREMENT;
            }
            current = PreviousPathNode(nodes, current);
        }
        if (classification > 0) {
            current = next;
            if (!nodes[current].progress) {
                probe->progress += PATH_PROBE_LAP_INCREMENT;
            }
        }
        if (current == PATH_PROBE_MISSING_NODE) {
            break;
        }
    } while (classification);
    if (nodes[current].branchLink & PATH_LINK_END) {
        current = PATH_PROBE_MISSING_NODE;
    }
    if (current != PATH_PROBE_MISSING_NODE) {
        InterpolateTrackPathProbeFrame(
            probe, position, &nodes[current], &nodes[next], &nodes[following], sample);
    }
    probe->nodeIndices[sample] = current;
    current = probe->nodeIndices[sample ^ 1];
    if (current != PATH_PROBE_MISSING_NODE) {
        do {
            next = NextPathNode(nodes, current);
            if (next == PATH_PROBE_MISSING_NODE) {
                current = PATH_PROBE_MISSING_NODE;
                break;
            }
            following = NextPathNode(nodes, next);
            if (following == PATH_PROBE_MISSING_NODE) {
                current = PATH_PROBE_MISSING_NODE;
                break;
            }
            classification = ClassifyPointAlongTrackSegment(
                position, &nodes[current], &nodes[next], &nodes[following]);
            if (classification < 0) {
                if (!nodes[current].progress) {
                    probe->progress -= PATH_PROBE_LAP_INCREMENT;
                    lapChange = -1;
                }
                current = PreviousPathNode(nodes, current);
            }
            if (classification > 0) {
                current = next;
                if (!nodes[current].progress) {
                    probe->progress += PATH_PROBE_LAP_INCREMENT;
                    lapChange = 1;
                }
            }
            if (current == PATH_PROBE_MISSING_NODE) {
                break;
            }
        } while (classification);
    }
    if (nodes[current].branchLink & PATH_LINK_END) {
        current = PATH_PROBE_MISSING_NODE;
    }
    if (current != PATH_PROBE_MISSING_NODE) {
        InterpolateTrackPathProbeFrame(
            probe, position, &nodes[current], &nodes[next], &nodes[following], sample ^ 1);
    }
    probe->nodeIndices[sample ^ 1] = current;
    SelectNearestTrackProbeBranch(nodes, probe, position);
    *(PathProbeVector *)upVector = *(PathProbeVector *)probe->sampleUpVectors[probe->activeSample];
    return lapChange;
}
