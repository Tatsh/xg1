#ifndef XG1_N64_TRACKPICKUPSPAWN_H
#define XG1_N64_TRACKPICKUPSPAWN_H

/**
 * @file
 * Spawning of reusable track pickups on a path segment.
 */

#include "n64/pickup/trackpickupload.h"

/** Negative threshold used by the original asymmetric lateral clamp, in world units.
 * @ghidraAddress USA: 0x8009b9d8
 */
#define PICKUP_SPAWN_NEGATIVE_CLEARANCE -100.0

/**
 * Pool published after its four reusable pickups have been constructed.
 * Allocation failure preserves the previous pointer. The view deliberately stops at the
 * slot array; the pool allocation has further recycling state.
 * @ghidraAddress USA: 0x801806ec
 */
extern ReusableTrackPickupPoolPrefix *g_pReusableTrackPickupPool;

/**
 * Place the first dormant reusable pickup on the selected path sample.
 * Negate sideOffset, scale by the selected side width, and apply the original asymmetric
 * 100-unit clearance comparisons. Copy the surface position and normal, set the orientation
 * target 100 units along that normal, and restart the selected variant after one frame.
 * Existing artwork, scale, lighting, and other pickup state are preserved.
 * @param path Readable path frame with activeSample zero or one and usable direction vectors.
 * @param sideOffset Signed fractional lateral placement; positive values select sideWidths[0].
 * @param variants Readable variant table; its indexed entry is read after the vector helpers.
 * @param index Valid nonnegative index in variants.
 * @return One after reactivating a dormant slot, or zero when all four slots are active.
 * @pre The pool and all four slot pointers are valid. Path, table, and pickup storage are
 * disjoint. Normalisation inputs have nonzero length. Vector helpers are initialised.
 * @ghidraAddress USA: 0x800a114c
 */
s32 SpawnReusableTrackPickupOnSegment(TrackPathProbeCandidate *path,
                                      f32 sideOffset,
                                      const u16 *variants,
                                      s32 index);

#endif
