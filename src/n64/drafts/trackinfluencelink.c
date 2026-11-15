#include "n64/drafts/trackinfluencelink.h"

void InitializeTrackInfluenceLinkPool(void) {
    s32 index = 0;
    TrackInfluenceLinkNode **head = &g_pTrackInfluenceLinkFreeHead;
    TrackInfluenceLinkNode *node = g_adTrackInfluenceLinks;

    do {
        node->next = *head;
        *head = node;
        ++index;
        ++node;
    } while (index < TRACK_INFLUENCE_LINK_CAPACITY);
}
