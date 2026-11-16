#include "n64/drafts/racerphysics.h"

#define SCREEN_FLASH_DELAY_TICK 1.0f
#define SCREEN_FLASH_INTENSITY_FADE_STEP 0.01

void UpdateRacerScreenFlashDecay(void) {
    s32 racerIndex;

    for (racerIndex = 0; racerIndex < g_nCollisionRacerLimit; racerIndex++) {
        RacerPhysicsStateCandidate *racer = &g_adRacerPhysicsStates[racerIndex];
        if (racer->screenFlashDelayFrames != 0.0f) {
            racer->screenFlashDelayFrames -= SCREEN_FLASH_DELAY_TICK;
        } else if (racer->screenFlashIntensity != 0.0f) {
            racer->screenFlashIntensity =
                (f32)((f64)racer->screenFlashIntensity - SCREEN_FLASH_INTENSITY_FADE_STEP);
            if ((f64)racer->screenFlashIntensity < 0.0) {
                racer->screenFlashIntensity = 0.0f;
            }
        }
    }
}
