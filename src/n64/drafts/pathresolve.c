#include "n64/drafts/pathresolve.h"

#include "n64/drafts/racerai.h"
#include "n64/pathselect.h"

typedef struct {
    f32 values[3];
} PathProbeVector;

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
        if (nodes[current].branchLink == PATH_LINK_END) {
            next = PATH_PROBE_MISSING_NODE;
        } else if (nodes[current + 1].branchLink == PATH_LINK_END) {
            next = current + 1;
        } else if (nodes[current + 1].branchLink & PATH_LINK_END) {
            next = nodes[current + 1].branchLink & PATH_LINK_INDEX_MASK;
        } else {
            next = current + 1;
        }
        if (next == PATH_PROBE_MISSING_NODE) {
            current = PATH_PROBE_MISSING_NODE;
            break;
        }
        if (nodes[next].branchLink == PATH_LINK_END) {
            following = PATH_PROBE_MISSING_NODE;
        } else if (nodes[next + 1].branchLink == PATH_LINK_END) {
            following = next + 1;
        } else if (nodes[next + 1].branchLink & PATH_LINK_END) {
            following = nodes[next + 1].branchLink & PATH_LINK_INDEX_MASK;
        } else {
            following = next + 1;
        }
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
            if (nodes[current - 1].branchLink == PATH_LINK_END) {
                current = PATH_PROBE_MISSING_NODE;
            } else if (nodes[current - 1].branchLink & PATH_LINK_END) {
                current = nodes[current - 1].branchLink & PATH_LINK_INDEX_MASK;
            } else {
                current--;
            }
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
            if (nodes[current].branchLink == PATH_LINK_END) {
                next = PATH_PROBE_MISSING_NODE;
            } else if (nodes[current + 1].branchLink == PATH_LINK_END) {
                next = current + 1;
            } else if (nodes[current + 1].branchLink & PATH_LINK_END) {
                next = nodes[current + 1].branchLink & PATH_LINK_INDEX_MASK;
            } else {
                next = current + 1;
            }
            if (next == PATH_PROBE_MISSING_NODE) {
                current = PATH_PROBE_MISSING_NODE;
                break;
            }
            if (nodes[next].branchLink == PATH_LINK_END) {
                following = PATH_PROBE_MISSING_NODE;
            } else if (nodes[next + 1].branchLink == PATH_LINK_END) {
                following = next + 1;
            } else if (nodes[next + 1].branchLink & PATH_LINK_END) {
                following = nodes[next + 1].branchLink & PATH_LINK_INDEX_MASK;
            } else {
                following = next + 1;
            }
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
                if (nodes[current - 1].branchLink == PATH_LINK_END) {
                    current = PATH_PROBE_MISSING_NODE;
                } else if (nodes[current - 1].branchLink & PATH_LINK_END) {
                    current = nodes[current - 1].branchLink & PATH_LINK_INDEX_MASK;
                } else {
                    current--;
                }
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
