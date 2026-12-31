#include "n64/audio/continuoussound.h"

#include "n64/race/raceinit.h"
#include "n64/results/resultsinit.h"

#define CONTINUOUS_SOUND_DISTANCE_LIMIT 28672.0f

void UpdateRacerContinuousSounds(void) {
    f32 distances[SPATIAL_SOUND_LISTENERS];
    s32 rankedRacers[SPATIAL_SOUND_LISTENERS];
    s32 selected[CONTINUOUS_SOUND_RACERS];
    s32 racer, nearestListener, slot, shift;
    f32 nearestDistance, distance;

    for (racer = 0; racer < g_nActiveRaceViewportCount; racer++) {
        if (g_adRacerPhysicsStates[racer].finishState) {
            g_anRacerSoundListeners[racer] = CONTINUOUS_SOUND_NO_LISTENER;
        } else {
            if (!g_anRacerEngineSoundRequested[racer]) {
                g_anRacerEngineSoundRequested[racer] = 1;
                QueueCallbackSoundEffect(
                    g_anVehicleEngineSoundSamples[g_adActiveRaceEntrantProfiles[racer]
                                                      ->vehicleIndex],
                    HandleRacerEngineSound,
                    0,
                    racer);
            }
            if (!g_anRacerWindSoundRequested[racer]) {
                g_anRacerWindSoundRequested[racer] = 1;
                QueueCallbackSoundEffect(
                    CONTINUOUS_SOUND_WIND_SAMPLE, HandleRacerWindSound, 0, racer);
            }
        }
    }
    if (g_nActiveRaceViewportCount < g_nCollisionRacerLimit &&
        g_nActiveRaceViewportCount < SPATIAL_SOUND_LISTENERS) {
        for (racer = 0; racer < SPATIAL_SOUND_LISTENERS; racer++) {
            distances[racer] = CONTINUOUS_SOUND_DISTANCE_LIMIT;
            rankedRacers[racer] = CONTINUOUS_SOUND_NO_LISTENER;
        }
        for (racer = g_nActiveRaceViewportCount; racer < g_nCollisionRacerLimit; racer++) {
            nearestDistance = CONTINUOUS_SOUND_DISTANCE_LIMIT;
            nearestListener = 0;
            for (slot = 0; slot < g_nActiveRaceViewportCount; slot++) {
                f32 dx, dy, dz;
                dx = g_adAudioListenerSnapshots[slot][g_nAudioSnapshotBank].targetPosition[0] -
                     g_adAudioRacerSnapshots[racer][g_nAudioSnapshotBank].position[0];
                dy = g_adAudioListenerSnapshots[slot][g_nAudioSnapshotBank].targetPosition[1] -
                     g_adAudioRacerSnapshots[racer][g_nAudioSnapshotBank].position[1];
                dz = g_adAudioListenerSnapshots[slot][g_nAudioSnapshotBank].targetPosition[2] -
                     g_adAudioRacerSnapshots[racer][g_nAudioSnapshotBank].position[2];
                distance = __builtin_sqrtf(dx * dx + dy * dy + dz * dz);
                if (distance < nearestDistance) {
                    nearestListener = slot;
                    nearestDistance = distance;
                }
            }
            g_anRacerSoundListeners[racer] = nearestListener;
            for (slot = 0; slot < SPATIAL_SOUND_LISTENERS; slot++) {
                if (nearestDistance < distances[slot]) {
                    for (shift = SPATIAL_SOUND_LISTENERS - 1; shift > slot; shift--) {
                        distances[shift] = distances[shift - 1];
                        rankedRacers[shift] = rankedRacers[shift - 1];
                    }
                    distances[slot] = nearestDistance;
                    rankedRacers[slot] = racer;
                    break;
                }
            }
        }
        /* The original clears only the four slot-sized entries. */
        for (racer = SPATIAL_SOUND_LISTENERS - 1; racer >= 0; racer--) {
            selected[racer] = 0;
        }
        for (racer = g_nActiveRaceViewportCount, slot = 0;
             racer < (g_nCollisionRacerLimit < SPATIAL_SOUND_LISTENERS ? g_nCollisionRacerLimit :
                                                                         SPATIAL_SOUND_LISTENERS);
             racer++, slot++) {
            if (rankedRacers[slot] >= 0) {
                selected[rankedRacers[slot]] = 1;
            }
        }
        for (racer = g_nActiveRaceViewportCount; racer < g_nCollisionRacerLimit; racer++) {
            g_anRacerEngineSoundEnabled[racer] = selected[racer];
            if (g_anRacerEngineSoundEnabled[racer] && !g_anRacerEngineSoundRequested[racer]) {
                g_anRacerEngineSoundRequested[racer] = 1;
                QueueCallbackSoundEffect(
                    CONTINUOUS_SOUND_REMOTE_ENGINE_SAMPLE, HandleRacerEngineSound, 0, racer);
            }
        }
    }
}
