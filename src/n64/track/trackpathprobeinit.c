#include "n64/race/racerreset.h"
#include "n64/track/trackpath.h"

enum { TRACK_PATH_PROBE_ABSENT_NODE = -1 };

typedef struct {
    f32 values[3];
} TrackPathInitialPosition;

void InitializeTrackPathProbe(f32 position[3],
                              TrackPathProbeCandidate *probe,
                              s32 recomputeClosest) {
    s32 node;
    f32 forwardZ;
    f32 lateralX;

    if (recomputeClosest) {
        node = FindClosestTrackPathNode(position[0], position[1], position[2]);
    } else {
        node = probe->nodeIndices[0];
    }
    forwardZ = g_flInitialTrackProbeForwardZ;
    lateralX = g_flInitialTrackProbeLateralX;
    probe->nodeIndices[0] = node;
    probe->nodeIndices[1] = TRACK_PATH_PROBE_ABSENT_NODE;
    /* Copy all source words before writing the destination, including when the arrays overlap. */
    *(TrackPathInitialPosition *)probe->initialPosition =
        *(const TrackPathInitialPosition *)position;
    probe->activeSample = 0;
    probe->progress = 0;
    probe->transitionNodeIndex = TRACK_PATH_PROBE_ABSENT_NODE;
    probe->sampleDirections[0][0] = 0.0f;
    probe->sampleDirections[0][1] = 0.0f;
    probe->sampleLateralDirections[0][1] = 0.0f;
    probe->sampleLateralDirections[0][2] = 0.0f;
    probe->sampleDirections[0][2] = forwardZ;
    probe->sampleLateralDirections[0][0] = lateralX;
}
