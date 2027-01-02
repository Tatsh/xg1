#ifndef XG1_LEVELGEOMETRY_H
#define XG1_LEVELGEOMETRY_H

/**
 * @file
 * Vertex batch record shared by the level loader and the track collision code.
 */

#include "ultratypes.h"

/** Vertex batch loaded by a level display list, read to compute collision triangle normals. */
typedef struct {
    /** Address of the batch with bit 31 cleared for Vtx vertices and set for three-short
     * positions, at 0x0. Readers set bit 31 to form the cached virtual address. */
    u32 vertexAddressAndFlags;
    s32 origin[3]; /*!< Origin of the track object whose display list loads the batch, at 0x4. */
} LevelVertexBatchCandidate;

#endif
