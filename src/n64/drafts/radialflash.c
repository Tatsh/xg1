#include "n64/drafts/areaexplosionupdate.h"
#include "n64/drafts/weaponupdate.h"
#include "n64/racer.h"
#include "n64/racerrankings.h"

void ApplyRadialRacerScreenFlash(RacerPhysicsStateCandidate *excludedRacer,
                                 f32 position[3],
                                 f32 radius) {
    f32 delta[3];
    f32 distance;
    s32 delayFrames;
    s32 index;

    for (index = 0; index < g_nCollisionRacerLimit; index++) {
        if (&g_adRacerPhysicsStates[index] == excludedRacer) {
            continue;
        }
        delta[0] = position[0] - g_adRacerPhysicsStates[index].position[0];
        delta[1] = position[1] - g_adRacerPhysicsStates[index].position[1];
        delta[2] = position[2] - g_adRacerPhysicsStates[index].position[2];
        distance = __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
        if (distance > g_flRadialFlashDistanceLimit) {
            continue;
        }
        if (distance <= radius) {
            g_adRacerPhysicsStates[index].screenFlashIntensity = g_flRadialFlashFullIntensity;
            delayFrames = 1;
        } else {
            g_adRacerPhysicsStates[index].screenFlashIntensity = InterpolateFloatWith4096Weight(
                g_flRadialFlashFalloffStart, 0.0f, distance - radius);
            delayFrames = 0;
        }
        g_adRacerPhysicsStates[index].screenFlashDelayFrames = (f32)delayFrames;
        g_adRacerPhysicsStates[index].screenFlashColor[0] = g_abRacerScreenFlashColors[0][0];
        g_adRacerPhysicsStates[index].screenFlashColor[1] = g_abRacerScreenFlashColors[0][1];
        g_adRacerPhysicsStates[index].screenFlashColor[2] = g_abRacerScreenFlashColors[0][2];
        g_adRacerPhysicsStates[index].screenFlashColor[3] = g_abRacerScreenFlashColors[0][3];
    }
}
