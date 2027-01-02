#ifndef XG1_N64_TWOSIDEDGRID_H
#define XG1_N64_TWOSIDEDGRID_H

/**
 * @file
 * Two-sided crossing tests of a segment through the track collision grid.
 */

#include "n64/track/sweptcollision.h"

/**
 * Test strict two-sided crossings in every grid column overlapping a segment.
 * Coordinates truncate before integer origin subtraction and cell-size division.
 * X and Z bounds clamp to the grid; Y bounds remain unclamped. Payload layers span
 * minimumY through minimumY+1. Null lists, zero counts, and point lights are skipped.
 * Traversal visits ascending X, then Z, then payload order, without stopping at a hit.
 * Normal output is cleared once. Crossings of kinds zero, one, and three contribute
 * normals; other kinds can report a hit without changing the sum. Endpoints remain
 * unchanged. Geometry comes from the active runtime independently of the grid root.
 * @param dataRoot Readable relocated root prefix providing grid bounds and cell pointers.
 * @param end Readable three-float endpoint in world units.
 * @param position Readable three-float segment start in world units.
 * @param normalSum Writable three-float sum of contributing triangle normals.
 * @return Bitwise OR of all triangle-list results, zero when every test misses.
 * @pre Cell size is positive. Coordinate truncations, differences, and indices fit s32.
 * @pre Inputs, normal output, grid storage, and geometry globals do not overlap.
 * @pre Payload lists are null-terminated and collision streams address valid geometry.
 * @pre Active level resources are relocated, and no concurrent collision query runs.
 * @ghidraAddress USA: 0x800b12ec
 */
s32 QueryTwoSidedCrossingsInTrackGrid(LevelDataRootPrefixCandidate *dataRoot,
                                      f32 *end,
                                      f32 *position,
                                      f32 *normalSum);

#endif
