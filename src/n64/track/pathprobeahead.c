#include "n64/race/racerai.h"
#include "n64/track/trackportalload.h"
#include "n64/weapon/chaseformationinit.h"

static __inline__ s32 NextProbePathNode(const TrackPathNodeCandidate *nodes, s32 index) {
    if (nodes[index].branchLink == PATH_LINK_END) {
        return PATH_PROBE_MISSING_NODE;
    } else if (nodes[index + 1].branchLink == PATH_LINK_END) {
        return index + 1;
    }
    return nodes[index + 1].branchLink & PATH_LINK_END ?
               nodes[index + 1].branchLink & PATH_LINK_INDEX_MASK :
               index + 1;
}

void InitializePathProbeAheadOfRacer(RacerPhysicsStateCandidate *racer,
                                     TrackPathProbeCandidate *probe,
                                     f32 distance) {
    TrackPathNodeCandidate *nodes = g_pLevelRuntime->dataRoot->pathNodes;
    TrackPathProbeCandidate *path = &racer->trackProbe.path;
    s32 current = path->nodeIndices[path->activeSample];
    u32 progress = path->progress & TRACK_PATH_PROGRESS_LAP_MASK;
    s32 next = NextProbePathNode(nodes, current);
    s32 following = NextProbePathNode(nodes, next);
    f32 position[3];
    f32 direction[3];
    f32 length;

    position[0] = nodes[current].position[0];
    position[1] = nodes[current].position[1];
    position[2] = nodes[current].position[2];
    do {
        if (nodes[next].branchLink == PATH_LINK_END) {
            next = nodes[current].branchLink;
            if (nodes[next].branchLink == PATH_LINK_END) {
                next = PATH_PROBE_MISSING_NODE;
            } else if (nodes[next + 1].branchLink == PATH_LINK_END) {
                next++;
            } else if (nodes[next + 1].branchLink & PATH_LINK_END) {
                next = nodes[next + 1].branchLink & PATH_LINK_INDEX_MASK;
            } else {
                next++;
            }
            following = NextProbePathNode(nodes, next);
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
        following = NextProbePathNode(nodes, next);
        if (!nodes[current].progress) {
            progress += PATH_PROBE_LAP_INCREMENT;
        }
    } while (distance > 0);
    probe->nodeIndices[0] = current;
    InitializeTrackPathProbe(position, probe, 0);
    probe->progress = progress;
    ResolveTrackPathProbeBranches(probe, position, direction);
}
