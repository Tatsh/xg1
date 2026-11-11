#include "n64/drafts/areaexplosionupdate.h"
#include "n64/drafts/weaponupdate.h"
#include "n64/racer.h"
#include "n64/racerrankings.h"

void ApplyRadialRacerScreenFlash(RacerPhysicsStateCandidate *excludedRacer,
                                 f32 position[3],
                                 f32 radius) {
    RacerPhysicsStateCandidate *racer;
    f32 delta[3];
    f32 distance;
    s32 delayFrames;
    s32 index;

    racer = g_adRacerPhysicsStates;
    for (index = 0; index < g_nCollisionRacerLimit; index++, racer++) {
        if (racer == excludedRacer) {
            continue;
        }
        delta[0] = position[0] - racer->position[0];
        delta[1] = position[1] - racer->position[1];
        delta[2] = position[2] - racer->position[2];
        distance = __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
        if (distance > g_flRadialFlashDistanceLimit) {
            continue;
        }
        if (distance <= radius) {
            racer->screenFlashIntensity = g_flRadialFlashFullIntensity;
            delayFrames = 1;
        } else {
            racer->screenFlashIntensity = InterpolateFloatWith4096Weight(
                g_flRadialFlashFalloffStart, 0.0f, distance - radius);
            delayFrames = 0;
        }
        racer->screenFlashDelayFrames = (f32)delayFrames;
        racer->screenFlashColor[0] = g_abRacerScreenFlashColors[0][0];
        racer->screenFlashColor[1] = g_abRacerScreenFlashColors[0][1];
        racer->screenFlashColor[2] = g_abRacerScreenFlashColors[0][2];
        racer->screenFlashColor[3] = g_abRacerScreenFlashColors[0][3];
    }
}
