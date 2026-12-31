#include "n64/track/trackpath.h"

s32 GetPreviousTrackPathNode(TrackPathNodeCandidate *nodes, s32 node) {
    u16 link = nodes[node - 1].branchLink;

    if (link == PATH_LINK_END) {
        return PATH_NODE_MISSING;
    }
    node--;
    if (link & PATH_LINK_END) {
        node = link & PATH_LINK_INDEX_MASK;
    }
    return node;
}

s32 GetNextTrackPathNode(TrackPathNodeCandidate *nodes, s32 node) {
    u16 link;

    if (nodes[node].branchLink == PATH_LINK_END) {
        return PATH_NODE_MISSING;
    }
    link = nodes[node + 1].branchLink;
    if (link == PATH_LINK_END) {
        return node + 1;
    }
    node++;
    if (link & PATH_LINK_END) {
        node = link & PATH_LINK_INDEX_MASK;
    }
    return node;
}
