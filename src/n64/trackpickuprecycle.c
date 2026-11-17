#include "common/vector.h"
#include "n64/drafts/racerphysics.h"
#include "n64/drafts/trackpickupload.h"

void RecyclePassedPickupPoolSlots(SceneObject *scene, SceneObject *previous) {
    ReusableTrackPickupPoolPrefix *pool = (ReusableTrackPickupPoolPrefix *)scene;
    TrackPickupCandidate *pickup;
    f32 relative[3];
    s32 slot;

    pool->nonAvailableSlotCount = 0;
    for (slot = 0; slot < PICKUP_LOAD_REUSABLE_SLOTS; slot++) {
        pickup = pool->slots[slot];
        if (pickup->phase != TRACK_PICKUP_AVAILABLE) {
            pool->nonAvailableSlotCount++;
            continue;
        }

        relative[0] = g_adRacerPhysicsStates[0].chassisEndpoints[1][0] - pickup->position[0];
        relative[1] = g_adRacerPhysicsStates[0].chassisEndpoints[1][1] - pickup->position[1];
        relative[2] = g_adRacerPhysicsStates[0].chassisEndpoints[1][2] - pickup->position[2];
        if ((f64)DotProduct3(relative, g_adRacerPhysicsStates[0].weaponAimDirection) >
            PICKUP_POOL_RECYCLE_DISTANCE) {
            pickup->phase = TRACK_PICKUP_DORMANT;
            pickup->scale = 0.0f;
        }
    }
}
