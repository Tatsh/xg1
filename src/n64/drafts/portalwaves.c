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
        amplitude = PORTAL_WAVE_POSITIVE_IMPULSE;
        if (simulation->velocity[index] < 0.0f) {
            amplitude = PORTAL_WAVE_NEGATIVE_IMPULSE;
        }
        neighborImpulse = amplitude * PORTAL_WAVE_NEIGHBOR_IMPULSE_SCALE;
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
            simulation->velocity[index] -= integratedHeight * PORTAL_WAVE_RESTORING_SCALE;
        }
    }
    for (row = 1; row < PORTAL_WAVE_SIDE - 1; row++) {
        for (column = 1, index = row * PORTAL_WAVE_SIDE + 1; column < PORTAL_WAVE_SIDE - 1;
             column++, index++) {
            amplitude = simulation->velocity[index];
            amplitude +=
                simulation->velocity[index - PORTAL_WAVE_SIDE - 1] * PORTAL_WAVE_DIAGONAL_WEIGHT;
            amplitude += simulation->velocity[index - PORTAL_WAVE_SIDE] * PORTAL_WAVE_AXIAL_WEIGHT;
            amplitude +=
                simulation->velocity[index - PORTAL_WAVE_SIDE + 1] * PORTAL_WAVE_DIAGONAL_WEIGHT;
            amplitude += simulation->velocity[index - 1] * PORTAL_WAVE_AXIAL_WEIGHT;
            amplitude += simulation->velocity[index + 1] * PORTAL_WAVE_AXIAL_WEIGHT;
            amplitude +=
                simulation->velocity[index + PORTAL_WAVE_SIDE - 1] * PORTAL_WAVE_DIAGONAL_WEIGHT;
            amplitude += simulation->velocity[index + PORTAL_WAVE_SIDE] * PORTAL_WAVE_AXIAL_WEIGHT;
            amplitude +=
                simulation->velocity[index + PORTAL_WAVE_SIDE + 1] * PORTAL_WAVE_DIAGONAL_WEIGHT;
            nextVelocity[row][column] = amplitude - amplitude * PORTAL_WAVE_FILTER_DAMPING;
            amplitude = simulation->height[index];
            amplitude +=
                simulation->height[index - PORTAL_WAVE_SIDE - 1] * PORTAL_WAVE_DIAGONAL_WEIGHT;
            amplitude += simulation->height[index - PORTAL_WAVE_SIDE] * PORTAL_WAVE_AXIAL_WEIGHT;
            amplitude +=
                simulation->height[index - PORTAL_WAVE_SIDE + 1] * PORTAL_WAVE_DIAGONAL_WEIGHT;
            amplitude += simulation->height[index - 1] * PORTAL_WAVE_AXIAL_WEIGHT;
            amplitude += simulation->height[index + 1] * PORTAL_WAVE_AXIAL_WEIGHT;
            amplitude +=
                simulation->height[index + PORTAL_WAVE_SIDE - 1] * PORTAL_WAVE_DIAGONAL_WEIGHT;
            amplitude += simulation->height[index + PORTAL_WAVE_SIDE] * PORTAL_WAVE_AXIAL_WEIGHT;
            amplitude +=
                simulation->height[index + PORTAL_WAVE_SIDE + 1] * PORTAL_WAVE_DIAGONAL_WEIGHT;
            nextHeight[row][column] = amplitude - amplitude * PORTAL_WAVE_FILTER_DAMPING;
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
