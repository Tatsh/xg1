#include "n64/drafts/levelresources.h"
#include "n64/drafts/racerai.h"
#include "n64/drafts/racerreset.h"

enum { FIRST_TRACK_PATH_NODE = 1 };

s32 FindClosestTrackPathNode(f32 x, f32 y, f32 z) {
    TrackPathNodeCandidate *nodes;
    TrackPathNodeCandidate *sequential;
    TrackPathNodeCandidate *node;
    s32 current;
    s32 linked;
    s32 best;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 distance;
    f32 bestDistance;

    nodes = g_pLevelRuntime->dataRoot->pathNodes;
    if (nodes == 0) {
        return -1;
    }

    current = FIRST_TRACK_PATH_NODE;
    best = FIRST_TRACK_PATH_NODE;
    dx = (f32)nodes[FIRST_TRACK_PATH_NODE].position[0] - x;
    dy = (f32)nodes[FIRST_TRACK_PATH_NODE].position[1] - y;
    dz = (f32)nodes[FIRST_TRACK_PATH_NODE].position[2] - z;
    bestDistance = __builtin_sqrtf(dx * dx + dy * dy + dz * dz);
    if (!(nodes[FIRST_TRACK_PATH_NODE].branchLink & PATH_LINK_END)) {
        sequential = &nodes[FIRST_TRACK_PATH_NODE];
        do {
            linked = current;
            do {
                node = nodes + linked;
                dx = (f32)node->position[0] - x;
                dy = (f32)node->position[1] - y;
                dz = (f32)node->position[2] - z;
                distance = __builtin_sqrtf(dx * dx + dy * dy + dz * dz);
                if (distance < bestDistance) {
                    bestDistance = distance;
                    best = linked;
                }
                linked = node->branchLink;
            } while (linked != current);
            sequential++;
            current++;
        } while (!(sequential->branchLink & PATH_LINK_END));
    }
    return best;
}
