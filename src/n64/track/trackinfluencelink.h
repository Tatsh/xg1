#ifndef XG1_N64_TRACKINFLUENCELINK_H
#define XG1_N64_TRACKINFLUENCELINK_H

/**
 * @file
 * Free-list pool of track-influence link nodes.
 */

#include "common/libultra/include/ultratypes.h"

/** Number of nodes linked during track-influence pool initialization. */
enum {
    TRACK_INFLUENCE_LINK_CAPACITY = 1024 /*!< Nodes in g_adTrackInfluenceLinks. */
};

/** Twelve-byte track-influence pool node; the first two words still need semantic recovery. */
typedef struct TrackInfluenceLinkNode {
    u32 unrecoveredPayload[2]; /*!< Unresolved data words; their use has not been found. */
    struct TrackInfluenceLinkNode *next; /*!< Previous free-list head while the node is free. */
} TrackInfluenceLinkNode;

/** Head of the track-influence free list. @ghidraAddress USA: 0x80106dc8 */
extern TrackInfluenceLinkNode *g_pTrackInfluenceLinkFreeHead;

/** Storage for the track-influence free-list nodes. @ghidraAddress USA: 0x80177768 */
extern TrackInfluenceLinkNode g_adTrackInfluenceLinks[TRACK_INFLUENCE_LINK_CAPACITY];

/** Link all pool nodes into the free list. @ghidraAddress USA: 0x800a13b0 */
void InitializeTrackInfluenceLinkPool(void);

#endif
