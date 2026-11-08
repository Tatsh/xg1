#include "n64/drafts/continuoussound.h"

#include "n64/drafts/raceinit.h"
#include "n64/drafts/resultsinit.h"

void UpdateRacerContinuousSounds(void) {
    f32 distances[SPATIAL_SOUND_LISTENERS];
    s32 rankedRacers[SPATIAL_SOUND_LISTENERS];
    s32 selected[RACE_SESSION_RACER_CAPACITY];
    s32 racer, listener, nearestListener, rank, shift;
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
            distances[racer] = g_flContinuousSoundRankingDistance;
            rankedRacers[racer] = CONTINUOUS_SOUND_NO_LISTENER;
        }
        for (racer = g_nActiveRaceViewportCount; racer < g_nCollisionRacerLimit; racer++) {
            nearestDistance = g_flContinuousSoundListenerDistance;
            nearestListener = 0;
            listener = 0;
            if (g_nActiveRaceViewportCount > 0) {
                f32 sourceX, sourceY, sourceZ;
                sourceX = g_adAudioRacerSnapshots[racer][g_nAudioSnapshotBank].position[0];
                sourceY = g_adAudioRacerSnapshots[racer][g_nAudioSnapshotBank].position[1];
                sourceZ = g_adAudioRacerSnapshots[racer][g_nAudioSnapshotBank].position[2];
                do {
                    f32 dx, dy, dz;
                    dx = g_adAudioListenerSnapshots[listener][g_nAudioSnapshotBank]
                             .targetPosition[0] -
                         sourceX;
                    dy = g_adAudioListenerSnapshots[listener][g_nAudioSnapshotBank]
                             .targetPosition[1] -
                         sourceY;
                    dz = g_adAudioListenerSnapshots[listener][g_nAudioSnapshotBank]
                             .targetPosition[2] -
                         sourceZ;
                    distance = __builtin_sqrtf(dx * dx + dy * dy + dz * dz);
                    if (distance < nearestDistance) {
                        nearestListener = listener;
                        nearestDistance = distance;
                    }
                    listener++;
                } while (listener < g_nActiveRaceViewportCount);
            }
            g_anRacerSoundListeners[racer] = nearestListener;
            for (rank = 0; rank < SPATIAL_SOUND_LISTENERS; rank++) {
                if (nearestDistance < distances[rank]) {
                    for (shift = SPATIAL_SOUND_LISTENERS - 1; shift > rank; shift--) {
                        distances[shift] = distances[shift - 1];
                        rankedRacers[shift] = rankedRacers[shift - 1];
                    }
                    distances[rank] = nearestDistance;
                    rankedRacers[rank] = racer;
                    break;
                }
            }
        }
        /* The original clears only the four listener-sized entries. */
        for (racer = SPATIAL_SOUND_LISTENERS - 1; racer >= 0; racer--) {
            selected[racer] = 0;
        }
        for (racer = g_nActiveRaceViewportCount, rank = 0;
             racer < (g_nCollisionRacerLimit < SPATIAL_SOUND_LISTENERS ? g_nCollisionRacerLimit :
                                                                         SPATIAL_SOUND_LISTENERS);
             racer++, rank++) {
            if (rankedRacers[rank] >= 0) {
                selected[rankedRacers[rank]] = 1;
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
