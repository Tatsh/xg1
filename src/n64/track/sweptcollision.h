#ifndef XG1_N64_SWEPTCOLLISION_H
#define XG1_N64_SWEPTCOLLISION_H

/**
 * @file
 * Swept collision of a moving point against the track collision resource.
 */

#include "n64/resource/levelresources.h"
#include "n64/track/trackcollisiongeometry.h"

/**
 * Incomplete collision resource view through root offset 0x53.
 * The common root prefix retains its verified 72-byte extent. Full roots extend beyond this view;
 * do not allocate or stride them with either prefix. Bytes at 0x48 remain unfinished.
 */
typedef struct {
    LevelDataRootPrefixCandidate level; /*!< Shared grid, field, path, and vertex-batch prefix. */
    u8 unrecovered48[4];                /*!< Unresolved root word at 0x48, not proven padding. */
    TrackCollisionNormalCandidate *normals;     /*!< Generated float normal table at root 0x4c. */
    TrackCollisionTriangleCandidate *triangles; /*!< Relocated triangle table at root 0x50. */
} TrackCollisionResourceRootPrefix;

#endif
