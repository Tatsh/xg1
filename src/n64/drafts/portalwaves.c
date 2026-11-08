#include "n64/drafts/portalwaves.h"

#include "common/random.h"

void UpdatePortalMembraneWaves(PortalMembraneSimulation *simulation, SceneObject *previous) {
    f32 nextVelocity[PORTAL_WAVE_SIDE][PORTAL_WAVE_SIDE];
    f32 nextHeight[PORTAL_WAVE_SIDE][PORTAL_WAVE_SIDE];
    f32 amplitude;
    f32 neighborImpulse;
    f32 integratedHeight;
    s32 row;
    s32 column;
    s32 index;

    if (!(simulation->updateTick & PORTAL_WAVE_IMPULSE_MASK)) {
        column = GenerateBoundedGameRandom(PORTAL_WAVE_RANDOM_RANGE) + PORTAL_WAVE_IMPULSE_COLUMN;
        row = GenerateBoundedGameRandom(PORTAL_WAVE_RANDOM_RANGE) + PORTAL_WAVE_IMPULSE_ROW;
        index = row * PORTAL_WAVE_SIDE + column;
        amplitude = g_flPortalWavePositiveImpulse;
        if (simulation->velocity[index] < 0.0f) {
            amplitude = g_flPortalWaveNegativeImpulse;
        }
        neighborImpulse = amplitude * g_flPortalWaveNeighborImpulseScale;
        simulation->velocity[index] += amplitude;
        simulation->velocity[row * (PORTAL_WAVE_SIDE - 1) + column] += neighborImpulse;
        simulation->velocity[row * (PORTAL_WAVE_SIDE + 1) + column] += neighborImpulse;
        simulation->velocity[index + 1] += neighborImpulse;
        simulation->velocity[index - 1] += neighborImpulse;
    }
    for (row = 0; row < PORTAL_WAVE_SIDE; row++) {
        for (column = 0; column < PORTAL_WAVE_SIDE; column++) {
            nextHeight[row][column] = 0.0f;
            nextVelocity[row][column] = 0.0f;
        }
    }
    for (row = 1; row < PORTAL_WAVE_SIDE - 1; row++) {
        for (column = 1, index = row * PORTAL_WAVE_SIDE + 1; column < PORTAL_WAVE_SIDE - 1;
             column++, index++) {
            integratedHeight = simulation->height[index] + simulation->velocity[index];
            simulation->height[index] = integratedHeight;
            simulation->velocity[index] -= integratedHeight * g_dPortalWaveRestoringScale;
        }
    }
    for (row = 1; row < PORTAL_WAVE_SIDE - 1; row++) {
        for (column = 1, index = row * PORTAL_WAVE_SIDE + 1; column < PORTAL_WAVE_SIDE - 1;
             column++, index++) {
            amplitude = simulation->velocity[index];
            amplitude +=
                simulation->velocity[index - PORTAL_WAVE_SIDE - 1] * g_dPortalWaveDiagonalWeight;
            amplitude += simulation->velocity[index - PORTAL_WAVE_SIDE] * g_dPortalWaveAxialWeight;
            amplitude +=
                simulation->velocity[index - PORTAL_WAVE_SIDE + 1] * g_dPortalWaveDiagonalWeight;
            amplitude += simulation->velocity[index - 1] * g_dPortalWaveAxialWeight;
            amplitude += simulation->velocity[index + 1] * g_dPortalWaveAxialWeight;
            amplitude +=
                simulation->velocity[index + PORTAL_WAVE_SIDE - 1] * g_dPortalWaveDiagonalWeight;
            amplitude += simulation->velocity[index + PORTAL_WAVE_SIDE] * g_dPortalWaveAxialWeight;
            amplitude +=
                simulation->velocity[index + PORTAL_WAVE_SIDE + 1] * g_dPortalWaveDiagonalWeight;
            nextVelocity[row][column] = amplitude - amplitude * g_dPortalWaveFilterDamping;
            amplitude = simulation->height[index];
            amplitude +=
                simulation->height[index - PORTAL_WAVE_SIDE - 1] * g_dPortalWaveDiagonalWeight;
            amplitude += simulation->height[index - PORTAL_WAVE_SIDE] * g_dPortalWaveAxialWeight;
            amplitude +=
                simulation->height[index - PORTAL_WAVE_SIDE + 1] * g_dPortalWaveDiagonalWeight;
            amplitude += simulation->height[index - 1] * g_dPortalWaveAxialWeight;
            amplitude += simulation->height[index + 1] * g_dPortalWaveAxialWeight;
            amplitude +=
                simulation->height[index + PORTAL_WAVE_SIDE - 1] * g_dPortalWaveDiagonalWeight;
            amplitude += simulation->height[index + PORTAL_WAVE_SIDE] * g_dPortalWaveAxialWeight;
            amplitude +=
                simulation->height[index + PORTAL_WAVE_SIDE + 1] * g_dPortalWaveDiagonalWeight;
            nextHeight[row][column] = amplitude - amplitude * g_dPortalWaveFilterDamping;
        }
    }
    for (row = 0; row < PORTAL_WAVE_SIDE; row++) {
        for (column = 0, index = row * PORTAL_WAVE_SIDE; column < PORTAL_WAVE_SIDE;
             column++, index++) {
            simulation->velocity[index] = nextVelocity[row][column];
            nextVelocity[row][column] = 0.0;
            simulation->height[index] = nextHeight[row][column];
            nextHeight[row][column] = 0.0;
        }
    }
    simulation->updateTick++;
}
