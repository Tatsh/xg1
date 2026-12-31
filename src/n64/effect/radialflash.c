#include "n64/effect/areaexplosionupdate.h"
#include "n64/race/racer.h"
#include "n64/race/racerrankings.h"
#include "n64/weapon/weaponupdate.h"

void ApplyRadialRacerScreenFlash(RacerPhysicsStateCandidate *excludedRacer,
                                 f32 position[3],
                                 f32 radius) {
    f32 delta[3];
    f32 distance;
    s32 delayFrames;
    s32 index;
    RacerPhysicsStateCandidate *racer;
    f32 *delay;
    u8 *color;

    for (index = 0; index < g_nCollisionRacerLimit; index++) {
        racer = &g_adRacerPhysicsStates[index];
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
        delay = &racer->screenFlashDelayFrames;
        *delay = (f32)delayFrames;
        color = g_abRacerScreenFlashColors[0];
        racer->screenFlashColor[0] = color[0];
        racer->screenFlashColor[1] = color[1];
        racer->screenFlashColor[2] = color[2];
        racer->screenFlashColor[3] = color[3];
    }
}
