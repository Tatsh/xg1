#ifndef XG1_N64_SEGMENTGRID_H
#define XG1_N64_SEGMENTGRID_H

/**
 * @file
 * Resolution of a segment through the track collision grid.
 */

#include "n64/track/sweptcollision.h"

/**
 * Resolve a segment against collision payloads in every overlapping grid column.
 * Coordinates truncate to signed integers before division by the grid cell size.
 * X and Z cell bounds clamp to the grid; Y layers use the original unclamped range.
 * Each payload spans its minimum Y layer and the next layer. Point-light payloads
 * and zero word counts are skipped. Every eligible triangle list is visited in
 * ascending X, then ascending Z, then payload order, even after a collision.
 * Normal output is cleared before traversal. Geometry tables come from the active
 * level runtime, independently of the root providing the grid configuration.
 * @param dataRoot Readable relocated root prefix with a valid row-major cell table.
 * @param end Readable three-float segment endpoint in world units.
 * @param position Writable three-float segment start, adjusted by each triangle-list query.
 * @param normalSum Writable three-float sum of normals from successful triangle tests.
 * @return Bitwise OR of the triangle-list results, zero when no list reports a hit.
 * @pre Cell size is positive. Coordinate truncations, differences, and indices fit s32.
 * @pre Inputs, normal output, grid storage, and geometry globals do not overlap.
 * @pre Cell payload lists are null-terminated and collision streams are valid.
 * @pre Active level resources are relocated, and no concurrent collision query runs.
 * @ghidraAddress USA: 0x800b054c
 */
s32 ResolveSegmentThroughTrackCollisionGrid(LevelDataRootPrefixCandidate *dataRoot,
                                            f32 *end,
                                            f32 *position,
                                            f32 *normalSum);

#endif
