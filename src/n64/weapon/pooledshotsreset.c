#include "n64/weapon/pooledshots.h"

void ResetPooledRacerShots(void) {
    s32 slot;

    for (slot = RACER_SHOT_CAPACITY - 1; slot >= 0; slot--) {
        g_sRacerShotPool.states[slot] = 0;
    }
    g_sRacerShotPool.activeCount = 0;
    for (slot = 0; slot < RACER_BEAM_CAPACITY; slot++) {
        g_sRacerBeamPool.states[slot] = 0;
        g_sRacerBeamPool.lengths[slot] = g_flRacerBeamInitialLength;
        g_sRacerBeamPool.owners[slot] = 0;
        g_sRacerBeamPool.refreshRequests[slot] = 0;
        g_sRacerBeamPool.unrecoveredResetState[slot] = 0;
    }
    g_nRacerBeamPoolResetWord = 0;
}
