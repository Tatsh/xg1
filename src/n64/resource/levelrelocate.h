#ifndef XG1_N64_LEVELRELOCATE_H
#define XG1_N64_LEVELRELOCATE_H

/**
 * @file
 * Relocation of the pointers in a loaded level data root against its asset base.
 */

#include "n64/track/sweptcollision.h"

/** Sixteen-byte path-attribute weight record selected by a node's attribute index.
 * The comparator reads slots zero, one, and three as signed words. The representation and
 * semantics of slot two remain to be established before the record is fully recovered.
 */
typedef struct TrackPathAttributeWeightsCandidate {
    s32 preferenceWeights[4]; /*!< Four word-sized criteria; slot two is not yet interpreted. */
} TrackPathAttributeWeightsCandidate;

/**
 * Incomplete level-root view through offset 0x5b, including relocation and collision metadata.
 * Shared prefix ranges remain unfinished. The complete allocation may extend beyond this view;
 * do not allocate, copy, or stride complete roots with the prefix.
 */
typedef struct {
    TrackCollisionResourceRootPrefix collision; /*!< Grid, field, geometry, and normal tables. */
    const TrackPathAttributeWeightsCandidate
        *pathAttributeWeights; /*!< Relocated weight table indexed by path-node attributeIndex. */
    s32 triangleCount; /*!< Signed number of eight-byte triangle descriptors at root offset 0x58. */
} LevelRelocationRootPrefix;

/**
 * Relocate level tables, expand triangle index deltas, and generate collision normals.
 * Decode addresses from their low twenty-four bits relative to assetBase. Optional root
 * pointers remain null; spatialCells is relocated unconditionally, including an encoded zero.
 * Vector-field boundaries cover lastIndex plus two records. Cell payload traversal stops at
 * a null or already relocated payload. Point-light entries with the RAM address bit are skipped;
 * unmarked entries, including zero, are relocated. Triangle batch and normal deltas accumulate
 * with unsigned sixteen-bit wrapping. Allocate one more normal than the greatest resulting
 * normal index, even for an empty triangle table. Generate normals only when a descriptor's
 * normal index equals the next index to generate; gaps and repeated indices are not filled.
 * Distinguish six-byte position vertices from full graphics vertices before reading coordinates.
 * Ignore the normal helper's result. Coincident vertices still advance the normal cursor while
 * leaving the corresponding output triplet unchanged.
 * @param dataRoot Writable view within the complete original level root.
 * @param assetBase Base of the complete decompressed metadata allocation.
 * @pre Root pointers still use their original encoded representation. Counts, tables, cell
 * lists, pointer lists, batch indices, and vertex indices address valid storage. Lists terminate.
 * The work arena has room for the normal table. Geometry and normals do not overlap, and their
 * storage does not overlap the root. Nondegenerate triangles are required for finite normals.
 * Run once per freshly decoded allocation; root-pointer relocation is not idempotent.
 * @ghidraAddress USA: 0x8004f498
 */
void RelocateLevelPointers(LevelRelocationRootPrefix *dataRoot, void *assetBase);

#endif
