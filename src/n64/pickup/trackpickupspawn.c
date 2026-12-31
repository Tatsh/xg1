#include "n64/pickup/trackpickupspawn.h"

s32 SpawnReusableTrackPickupOnSegment(TrackPathProbeCandidate *path,
                                      f32 sideOffset,
                                      const u16 *variants,
                                      s32 index) {
    u16 *variantsData;
    ReusableTrackPickupPoolPrefix *pool = g_pReusableTrackPickupPool;
    TrackPickupCandidate *object;
    f32 normal[3];
    f32 *lateral;
    s32 slot;
    f32 scale;

    slot = 0;
    variantsData = (u16 *)(index * sizeof(*variants) + (u32)variants);
    for (; slot < PICKUP_LOAD_REUSABLE_SLOTS; slot++) {
        object = pool->slots[slot];
        if (object->phase == TRACK_PICKUP_DORMANT) {
            scale = -sideOffset;
            if (scale > 0.0) {
                sideOffset = path->sideWidths[1] * scale;
                if (path->sideWidths[1] - sideOffset < PICKUP_LOAD_ORIENTATION_OFFSET) {
                    sideOffset = path->sideWidths[1] - PICKUP_LOAD_ORIENTATION_OFFSET;
                }
            } else {
                sideOffset = path->sideWidths[0] * scale;
                /* The original comparison uses the opposite side's width. */
                if (path->sideWidths[1] - sideOffset > PICKUP_SPAWN_NEGATIVE_CLEARANCE) {
                    sideOffset = path->sideWidths[0] - PICKUP_LOAD_ORIENTATION_OFFSET;
                    sideOffset = -sideOffset;
                }
            }
            lateral = path->sampleLateralDirections[path->activeSample];
            object->position[0] =
                path->samplePositions[path->activeSample][0] + lateral[0] * sideOffset;
            object->position[1] =
                path->samplePositions[path->activeSample][1] + lateral[1] * sideOffset;
            object->position[2] =
                path->samplePositions[path->activeSample][2] + lateral[2] * sideOffset;
            CrossProductWithXAxisFallback(path->sampleLateralDirections[path->activeSample],
                                          path->sampleDirections[path->activeSample],
                                          normal);
            NormalizeVectorComponentsUnchecked(&normal[0], &normal[1], &normal[2]);
            object->upVector[0] = normal[0];
            object->upVector[1] = normal[1];
            object->upVector[2] = normal[2];
            object->orientationTarget[0] =
                object->position[0] + object->upVector[0] * PICKUP_LOAD_ORIENTATION_OFFSET;
            object->orientationTarget[1] =
                object->position[1] + object->upVector[1] * PICKUP_LOAD_ORIENTATION_OFFSET;
            object->orientationTarget[2] =
                object->position[2] + object->upVector[2] * PICKUP_LOAD_ORIENTATION_OFFSET;
            object->localVariants[0] = *variantsData;
            object->variantIndex = PICKUP_LOAD_BEFORE_FIRST_VARIANT;
            object->phase = TRACK_PICKUP_WAITING;
            object->remainingFrames = PICKUP_LOAD_DEFAULT_DELAY;
            return 1;
        }
    }
    return 0;
}
