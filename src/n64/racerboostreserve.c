#include "n64/drafts/racerphysics.h"

enum { RACER_BOOST_QUEUE_CAPACITY = 6, RACER_BOOST_READY_TIMER = -1 };

s32 ReserveRacerPickupSlot(RacerPhysicsStateCandidate *racer) {
    s32 count = racer->boostTimerCount;
    s32 index;

    if (count == RACER_BOOST_QUEUE_CAPACITY) {
        return 0;
    }
    for (index = count; index > 0; index--) {
        racer->boostTimers[index] = racer->boostTimers[index - 1];
    }
    racer->boostTimers[0] = RACER_BOOST_READY_TIMER;
    racer->boostTimerCount++;
    racer->availableBoostCharges++;
    return 1;
}
