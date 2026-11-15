#include "n64/drafts/resultsinit.h"
#include "n64/drafts/rumbleupdate.h"

enum { RACER_RUMBLE_DECAY_NUMERATOR = 3, RACER_RUMBLE_DECAY_DENOMINATOR = 4 };

void RequestRacerControllerRumble(RacerPhysicsStateCandidate *racer,
                                  s32 frames,
                                  s32 randomActivationPeriod) {
    s32 racerIndex = racer->soundRacerIndex;
    s32 port;
    RumbleRequestState *requests;
    s32 *remaining;
    s32 *period;
    s32 *threshold;
    s32 *periodBase;
    s32 *thresholdBase;

    if (racerIndex < 0 || racerIndex >= g_nRaceLocalPlayerCount || racer->finishState) {
        return;
    }
    port = g_adActiveRaceEntrantProfiles[racerIndex]->controllerIndex;
    if ((u32)port >= CONTROLLER_PORT_COUNT) {
        return;
    }
    requests = &g_sRumbleRequestState;
    remaining = &requests->framesRemaining[port];
    if (*remaining < frames) {
        periodBase = requests->randomActivationPeriod;
        period = &periodBase[port];
        *remaining = frames;
        *period = randomActivationPeriod;
        thresholdBase = requests->decayFrameThreshold;
        threshold = &thresholdBase[port];
        *threshold = *remaining * RACER_RUMBLE_DECAY_NUMERATOR / RACER_RUMBLE_DECAY_DENOMINATOR;
    }
}
