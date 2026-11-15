#include "n64/drafts/continuoussound.h"
#include "n64/drafts/raceinit.h"

void InitializeRacerContinuousSoundSlots(void) {
    s32 racer;

    for (racer = 0;
         racer < (g_nCollisionRacerLimit <= SPATIAL_SOUND_LISTENERS ? g_nCollisionRacerLimit :
                                                                      SPATIAL_SOUND_LISTENERS);
         racer++) {
        if (racer < g_nActiveRaceViewportCount) {
            g_anRacerSoundListeners[racer] = racer;
            g_anRacerEngineSoundRequested[racer] = 0;
            g_anRacerEngineSoundEnabled[racer] = 1;
        } else {
            g_anRacerSoundListeners[racer] = 0;
            g_anRacerEngineSoundRequested[racer] = 0;
            g_anRacerEngineSoundEnabled[racer] = 0;
        }
        g_anRacerWindSoundRequested[racer] = 0;
    }
}
