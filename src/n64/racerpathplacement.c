#include "n64/chaseformationinit.h"
#include "n64/drafts/racerai.h"
#include "n64/drafts/racerreset.h"

#define RACER_PATH_PLACEMENT_UP_SCALE 0.01220703125f

static __inline__ s32 NextPlacementPathNode(const TrackPathNodeCandidate *nodes, s32 index) {
    if (nodes[index].branchLink == PATH_LINK_END) {
        return PATH_PROBE_MISSING_NODE;
    } else if (nodes[index + 1].branchLink == PATH_LINK_END) {
        return index + 1;
    }
    if (nodes[index + 1].branchLink & PATH_LINK_END) {
        index = nodes[index + 1].branchLink & PATH_LINK_INDEX_MASK;
    } else {
        index++;
    }
    return index;
}

void InitializeRacerAheadAlongTrackPath(RacerPhysicsStateCandidate *reference,
                                        RacerPhysicsStateCandidate *racer,
                                        f32 distance) {
    TrackPathNodeCandidate *nodes = g_pLevelRuntime->dataRoot->pathNodes;
    TrackPathProbeCandidate *path = &reference->trackProbe.path;
    s32 current = path->nodeIndices[path->activeSample];
    u32 progress = path->progress & TRACK_PATH_PROGRESS_LAP_MASK;
    s32 next = NextPlacementPathNode(nodes, current);
    s32 following = NextPlacementPathNode(nodes, next);
    f32 position[3];
    f32 direction[3];
    f32 length;

    position[0] = nodes[current].position[0];
    position[1] = nodes[current].position[1];
    position[2] = nodes[current].position[2];
    do {
        if (nodes[next].branchLink == PATH_LINK_END) {
            s32 link = nodes[current].branchLink;
            next = NextPlacementPathNode(nodes, link);
            following = NextPlacementPathNode(nodes, next);
        }
        direction[0] = nodes[next].position[0] - position[0];
        length = direction[0] * direction[0];
        direction[1] = nodes[next].position[1] - position[1];
        length += direction[1] * direction[1];
        direction[2] = nodes[next].position[2] - position[2];
        length += direction[2] * direction[2];
        length = __builtin_sqrtf(length);
        distance -= length;
        current = next;
        position[0] = nodes[current].position[0];
        position[1] = nodes[current].position[1];
        position[2] = nodes[current].position[2];
        next = following;
        following = NextPlacementPathNode(nodes, next);
        if (!nodes[current].progress) {
            progress += PATH_PROBE_LAP_INCREMENT;
        }
    } while (distance > 0);
    direction[0] = nodes[next].position[0] - position[0];
    direction[1] = nodes[next].position[1] - position[1];
    direction[2] = nodes[next].position[2] - position[2];
    position[0] -= nodes[next].upVector[0] * RACER_PATH_PLACEMENT_UP_SCALE;
    position[1] -= nodes[next].upVector[1] * RACER_PATH_PLACEMENT_UP_SCALE;
    position[2] -= nodes[next].upVector[2] * RACER_PATH_PLACEMENT_UP_SCALE;
    racer->trackProbe.path.nodeIndices[0] = current;
    racer->chaseLongitudinalCorrection = 0;
    InitializeRacerRaceState(racer, direction, position, 0);
    racer->trackProbe.path.progress = progress;
    ResolveTrackPathProbeBranches(&racer->trackProbe.path, position, direction);
    racer->controlMode = RACER_CONTROL_TRACK_MOTION;
    /* Control-word semantics at 0x6fc remain unfinished. */
    *(s32 *)racer->unrecoveredFinishState = 0;
    racer->soundRacerIndex = 1;
}
