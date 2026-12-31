#include "n64/track/pathselect.h"

#include "n64/race/racerai.h"

void SelectNearestTrackProbeBranch(TrackPathNodeCandidate *nodes,
                                   TrackPathProbeCandidate *probe,
                                   f32 *position) {
    f32 offset[2][4];
    f32 currentDistance, alternateDistance;
    s32 node;

    if (probe->nodeIndices[0] == PATH_PROBE_MISSING_NODE) {
        probe->activeSample = 1;
        return;
    }
    if (probe->nodeIndices[1] == PATH_PROBE_MISSING_NODE) {
        probe->activeSample = 0;
        return;
    }

    offset[0][0] = probe->samplePositions[probe->activeSample][0] - position[0];
    offset[0][1] = probe->samplePositions[probe->activeSample][1] - position[1];
    offset[0][2] = probe->samplePositions[probe->activeSample][2] - position[2];
    currentDistance = __builtin_sqrtf(offset[0][0] * offset[0][0] + offset[0][1] * offset[0][1] +
                                      offset[0][2] * offset[0][2]);
    offset[1][0] = probe->samplePositions[probe->activeSample ^ 1][0] - position[0];
    offset[1][1] = probe->samplePositions[probe->activeSample ^ 1][1] - position[1];
    offset[1][2] = probe->samplePositions[probe->activeSample ^ 1][2] - position[2];
    alternateDistance = __builtin_sqrtf(offset[1][0] * offset[1][0] + offset[1][1] * offset[1][1] +
                                        offset[1][2] * offset[1][2]);
    if (alternateDistance < currentDistance) {
        probe->activeSample ^= 1;
    }
    node = probe->nodeIndices[probe->activeSample];
    if ((nodes[node].branchLink & PATH_LINK_INDEX_MASK) == node) {
        probe->nodeIndices[probe->activeSample ^ 1] = PATH_PROBE_MISSING_NODE;
    }
}
