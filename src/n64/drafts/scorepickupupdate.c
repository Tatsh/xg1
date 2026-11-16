#include "scorepickupupdate.h"

#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define UPDATE_ARTWORK(panel)                                                                      \
    do {                                                                                           \
        while ((panel)->lastSimulationTick < g_nSimulationTick) {                                  \
            UpdateWavingPanelOscillators(panel);                                                   \
            (panel)->lastSimulationTick = (s32)((u32)(panel)->lastSimulationTick + 1);             \
            if ((panel)->lastSimulationTick <                                                      \
                (s32)((u32)g_nSimulationTick - SCORE_PICKUP_MAX_CATCHUP_LAG)) {                    \
                (panel)->lastSimulationTick = g_nSimulationTick;                                   \
            }                                                                                      \
        }                                                                                          \
    } while (0)

void UpdateScorePickupState(ScorePickupState *state, f32 position[3]) {
    f32 beamDirection[3];
    f32 relative[3];
    f32 explosionDirection[4];
    WavingArtworkPanel *artwork = state->artwork;
    RacerPhysicsStateCandidate *racer;
    f32 beamLength;
    f32 projection;
    s32 i;

    switch (state->phase) {
    case SCORE_PICKUP_HIDDEN:
        state->phaseProgress = (s32)((u32)state->phaseProgress + 1);
        if (state->phaseProgress >= SCORE_PICKUP_RESPAWN_TICKS) {
            state->phaseProgress = 0;
            state->phase = SCORE_PICKUP_GROWING;
        }
        break;
    case SCORE_PICKUP_AVAILABLE:
        UPDATE_ARTWORK(artwork);
        state->phaseProgress = (s32)((u32)state->phaseProgress + 1);
        for (i = 0; i < g_nCollisionRacerLimit; i++) {
            if (state->excludedRacer == &g_adRacerPhysicsStates[i]) {
                continue;
            }
            if ((f64)sqrtf((g_adRacerPhysicsStates[i].position[0] - position[0]) *
                               (g_adRacerPhysicsStates[i].position[0] - position[0]) +
                           (g_adRacerPhysicsStates[i].position[1] - position[1]) *
                               (g_adRacerPhysicsStates[i].position[1] - position[1]) +
                           (g_adRacerPhysicsStates[i].position[2] - position[2]) *
                               (g_adRacerPhysicsStates[i].position[2] - position[2])) <
                SCORE_PICKUP_COLLECTION_RADIUS) {
                g_adRacerPhysicsStates[i].score = (s32)((u32)g_adRacerPhysicsStates[i].score + 1);
                g_adRacerPhysicsStates[i].health =
                    (f32)MIN((f64)g_adRacerPhysicsStates[i].health + SCORE_PICKUP_HEALTH_GAIN,
                             SCORE_PICKUP_HEALTH_MAXIMUM);
                PlayRacerSpatialSound(&g_adRacerPhysicsStates[i], SCORE_PICKUP_COLLECT_SOUND);
                state->phaseProgress = SCORE_PICKUP_FULL_PROGRESS;
                state->phase = SCORE_PICKUP_COLLECTED;
                break;
            }
        }
        if (state->phase != SCORE_PICKUP_AVAILABLE) {
            break;
        }
        if (g_sRacerShotPool.activeCount) {
            for (i = 0; i < RACER_SHOT_CAPACITY; i++) {
                if (g_sRacerShotPool.states[i] == RACER_SHOT_FLYING &&
                    (f64)sqrtf((g_sRacerShotPool.positions[i][0] - position[0]) *
                                   (g_sRacerShotPool.positions[i][0] - position[0]) +
                               (g_sRacerShotPool.positions[i][1] - position[1]) *
                                   (g_sRacerShotPool.positions[i][1] - position[1]) +
                               (g_sRacerShotPool.positions[i][2] - position[2]) *
                                   (g_sRacerShotPool.positions[i][2] - position[2])) <
                        SCORE_PICKUP_SHOT_HIT_RADIUS) {
                    g_sRacerShotPool.states[i] = RACER_SHOT_IMPACT;
                    g_sRacerShotPool.remainingTicks[i] = RACER_SHOT_IMPACT_STAGES - 1;
                    g_sRacerShotPool.impactTicks[i] = 0;
                    explosionDirection[1] = -state->upVector[0];
                    explosionDirection[2] = -state->upVector[1];
                    explosionDirection[3] = -state->upVector[2];
                    CreateAreaExplosionWithDebris(position,
                                                  explosionDirection,
                                                  SCORE_PICKUP_EXPLOSION_EXCLUDED_RACERS,
                                                  SCORE_PICKUP_EXPLOSION_KIND);
                    state->phaseProgress = SCORE_PICKUP_FULL_PROGRESS;
                    state->phase = SCORE_PICKUP_COLLECTED;
                    break;
                }
            }
        }
        if (state->phase != SCORE_PICKUP_AVAILABLE) {
            break;
        }
        for (i = 0; i < RACER_BEAM_CAPACITY; i++) {
            if (g_sRacerBeamPool.states[i] != RACER_BEAM_ACTIVE) {
                continue;
            }
            racer = g_sRacerBeamPool.owners[i];
            beamDirection[0] =
                (f32)(racer->weaponAimDirection[0] *
                      ((f64)g_sRacerBeamPool.lengths[i] * SCORE_PICKUP_BEAM_WORLD_SCALE));
            beamDirection[1] =
                (f32)(racer->weaponAimDirection[1] *
                      ((f64)g_sRacerBeamPool.lengths[i] * SCORE_PICKUP_BEAM_WORLD_SCALE));
            beamDirection[2] =
                (f32)(racer->weaponAimDirection[2] *
                      ((f64)g_sRacerBeamPool.lengths[i] * SCORE_PICKUP_BEAM_WORLD_SCALE));
            beamLength =
                sqrtf(beamDirection[0] * beamDirection[0] + beamDirection[1] * beamDirection[1] +
                      beamDirection[2] * beamDirection[2]);
            guNormalize(&beamDirection[0], &beamDirection[1], &beamDirection[2]);
            relative[0] = position[0] - racer->chassisEndpoints[0][0];
            relative[1] = position[1] - racer->chassisEndpoints[0][1];
            relative[2] = position[2] - racer->chassisEndpoints[0][2];
            projection = DotProduct3(relative, beamDirection);
            if ((f64)projection < (f64)beamLength + SCORE_PICKUP_BEAM_HIT_RADIUS) {
                relative[0] = racer->chassisEndpoints[0][0] + beamDirection[0] * projection;
                relative[1] = racer->chassisEndpoints[0][1] + beamDirection[1] * projection;
                relative[2] = racer->chassisEndpoints[0][2] + beamDirection[2] * projection;
                relative[0] = position[0] - relative[0];
                relative[1] = position[1] - relative[1];
                relative[2] = position[2] - relative[2];
                if ((f64)sqrtf(relative[0] * relative[0] + relative[1] * relative[1] +
                               relative[2] * relative[2]) < SCORE_PICKUP_BEAM_HIT_RADIUS) {
                    g_sRacerBeamPool.lengths[i] =
                        (f32)(((f64)projection - SCORE_PICKUP_BEAM_HIT_RADIUS) *
                              SCORE_PICKUP_BEAM_LENGTH_SCALE);
                    relative[0] =
                        (f32)(racer->chassisEndpoints[0][0] +
                              racer->weaponAimDirection[0] * ((f64)g_sRacerBeamPool.lengths[i] *
                                                              SCORE_PICKUP_BEAM_WORLD_SCALE));
                    relative[1] =
                        (f32)(racer->chassisEndpoints[0][1] +
                              racer->weaponAimDirection[1] * ((f64)g_sRacerBeamPool.lengths[i] *
                                                              SCORE_PICKUP_BEAM_WORLD_SCALE));
                    relative[2] =
                        (f32)(racer->chassisEndpoints[0][2] +
                              racer->weaponAimDirection[2] * ((f64)g_sRacerBeamPool.lengths[i] *
                                                              SCORE_PICKUP_BEAM_WORLD_SCALE));
                    explosionDirection[1] = -state->upVector[0];
                    explosionDirection[2] = -state->upVector[1];
                    explosionDirection[3] = -state->upVector[2];
                    CreateAreaExplosionWithDebris(position,
                                                  explosionDirection,
                                                  SCORE_PICKUP_EXPLOSION_EXCLUDED_RACERS,
                                                  SCORE_PICKUP_EXPLOSION_KIND);
                    state->phaseProgress = SCORE_PICKUP_FULL_PROGRESS;
                    state->phase = SCORE_PICKUP_COLLECTED;
                    break;
                }
            }
        }
        break;
    case SCORE_PICKUP_GROWING:
        UPDATE_ARTWORK(artwork);
        state->phaseProgress = (s32)((u32)state->phaseProgress + SCORE_PICKUP_GROWTH_STEP);
        if (state->phaseProgress >= SCORE_PICKUP_FULL_PROGRESS) {
            state->phaseProgress = 0;
            state->phase = SCORE_PICKUP_AVAILABLE;
        }
        break;
    case SCORE_PICKUP_COLLECTED:
        UPDATE_ARTWORK(artwork);
        state->phaseProgress = (s32)((u32)state->phaseProgress - SCORE_PICKUP_COLLECTION_FADE_STEP);
        if (state->phaseProgress <= 0) {
            state->phaseProgress = 0;
            state->phase = SCORE_PICKUP_HIDDEN;
        }
        break;
    case SCORE_PICKUP_EXPIRING:
        UPDATE_ARTWORK(artwork);
        state->phaseProgress = (s32)((u32)state->phaseProgress - SCORE_PICKUP_EXPIRY_FADE_STEP);
        if (state->phaseProgress <= 0) {
            state->phaseProgress = 0;
            state->phase = SCORE_PICKUP_HIDDEN;
        }
        break;
    }
    if (state->excludedRacer) {
        state->exclusionFrames = (s32)((u32)state->exclusionFrames - 1);
        if (state->exclusionFrames <= 0) {
            state->excludedRacer = 0;
        }
    }
}
