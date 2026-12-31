#include "math.h"
#include "n64/frontend/wavingartwork.h"

void UpdateWavingPanelOscillators(WavingArtworkPanel *panel) {
    s32 channel;
    s32 age;
    f32 firstPhase;
    f32 secondPhase;
    f32 firstWave;
    f32 secondWave;
    f32 *sample;
    f64 firstWeight = 0.25;
    f64 secondWeight = 0.75;

    for (channel = 0; channel < WAVING_ARTWORK_WAVE_CHANNEL_COUNT; channel++) {
        for (age = WAVING_ARTWORK_HISTORY_COUNT - 1; age > 0; age--) {
            panel->displacementHistory[age][channel] = panel->displacementHistory[age - 1][channel];
        }
        sample = &panel->displacementHistory[0][channel];
        switch (channel) {
        case 0:
            firstPhase = secondPhase = panel->componentPhases[0];
            break;
        case 1:
            firstPhase = panel->componentPhases[0];
            secondPhase = panel->componentPhases[1];
            break;
        case 2:
            firstPhase = secondPhase = panel->componentPhases[1];
            break;
        case 3:
            firstPhase = panel->componentPhases[2];
            secondPhase = panel->componentPhases[1];
            break;
        case 4:
            firstPhase = secondPhase = panel->componentPhases[2];
            break;
        default:
            *sample = 0.0f;
            continue;
        }
        firstWave = sinf(panel->wavePhase + sinf(firstPhase));
        secondWave = sinf(panel->wavePhase + sinf(secondPhase));
        panel->displacementHistory[0][channel] =
            firstWave * firstWeight + secondWave * secondWeight;
    }
    panel->wavePhase += panel->phaseRate * 0.1;
    panel->wavePhase += (sinf(panel->variationPhase) * panel->phaseRate) * 0.125;
    if (panel->phaseVariationRate > 0.001) {
        panel->variationPhase += panel->phaseVariationRate * 0.1;
        panel->componentPhases[0] += panel->phaseVariationRate * 0.07;
        panel->componentPhases[1] += panel->phaseVariationRate * 0.08;
        panel->componentPhases[2] += panel->phaseVariationRate * 0.09;
        if (panel->variationPhase >= WAVING_ARTWORK_PHASE_PERIOD) {
            panel->variationPhase -= WAVING_ARTWORK_PHASE_PERIOD;
        }
        if (panel->componentPhases[0] >= WAVING_ARTWORK_PHASE_PERIOD) {
            panel->componentPhases[0] -= WAVING_ARTWORK_PHASE_PERIOD;
        }
        if (panel->componentPhases[1] >= WAVING_ARTWORK_PHASE_PERIOD) {
            panel->componentPhases[1] -= WAVING_ARTWORK_PHASE_PERIOD;
        }
        if (panel->componentPhases[2] >= WAVING_ARTWORK_PHASE_PERIOD) {
            panel->componentPhases[2] -= WAVING_ARTWORK_PHASE_PERIOD;
        }
    } else {
        if (panel->variationPhase > 0.001) {
            panel->variationPhase += 0.1;
            if (panel->variationPhase >= WAVING_ARTWORK_PHASE_PERIOD) {
                panel->variationPhase = 0.0f;
            }
        }
        if (panel->componentPhases[0] > 0.001) {
            panel->componentPhases[0] += 0.07;
            if (panel->componentPhases[0] >= WAVING_ARTWORK_PHASE_PERIOD) {
                panel->componentPhases[0] = 0.0f;
            }
        }
        if (panel->componentPhases[1] > 0.001) {
            panel->componentPhases[1] += 0.08;
            if (panel->componentPhases[1] >= WAVING_ARTWORK_PHASE_PERIOD) {
                panel->componentPhases[1] = 0.0f;
            }
        }
        if (panel->componentPhases[2] > 0.001) {
            panel->componentPhases[2] += 0.09;
            if (panel->componentPhases[2] >= WAVING_ARTWORK_PHASE_PERIOD) {
                panel->componentPhases[2] = 0.0f;
            }
        }
    }
}
