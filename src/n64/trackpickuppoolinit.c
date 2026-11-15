#include "n64/drafts/sceneobjectload.h"
#include "n64/drafts/trackpickupload.h"
#include "n64/drafts/trackpickupspawn.h"

void InitializeReusableTrackPickupPool(void) {
    ReusableTrackPickupPoolPrefix *pool = AllocateSceneObject(PICKUP_POOL_BYTES);
    s32 slot;

    if (pool != 0) {
        pool->flags = PICKUP_POOL_SCENE_FLAGS;
        pool->scene.update = RecyclePassedPickupPoolSlots;
        pool->scene.render = 0;
        pool->position[0] = 0.0f;
        pool->position[1] = 0.0f;
        pool->position[2] = 0.0f;
        for (slot = 0; slot < PICKUP_LOAD_REUSABLE_SLOTS; slot++) {
            LoadTrackPickup((TrackPickupSceneRecord *)&g_adReusableTrackPickupTemplate, pool, slot);
        }
        pool->nonAvailableSlotCount = 0;
        pool->initialCounter = PICKUP_POOL_INITIAL_COUNTER;
        g_pReusableTrackPickupPool = pool;
    }
}
