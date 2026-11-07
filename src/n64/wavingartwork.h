#ifndef XG1_WAVINGARTWORK_H
#define XG1_WAVINGARTWORK_H

#include "gbi.h"
#include "menuentry.h"

enum {
    WAVING_ARTWORK_HISTORY_COUNT = 64,
    WAVING_ARTWORK_WAVE_CHANNEL_COUNT = 5,
    WAVING_ARTWORK_VERTEX_ROWS = 5,
    WAVING_ARTWORK_VERTEX_COLUMNS = 8
};

typedef Vtx WavingArtworkVertexBank[WAVING_ARTWORK_VERTEX_ROWS][WAVING_ARTWORK_VERTEX_COLUMNS];

struct WavingArtworkPanel {
    f32 displacementHistory[WAVING_ARTWORK_HISTORY_COUNT][WAVING_ARTWORK_WAVE_CHANNEL_COUNT];
    f32 phaseRate;
    f32 displacementScale;
    f32 phaseVariationRate;
    f32 componentPhases[3];
    f32 wavePhase;
    f32 variationPhase;
    WavingArtworkVertexBank *vertices;
    u16 vertexAllocationHandle;
    u16 textureAllocationHandle;
    u8 *texturePixels;
    u16 *texturePalette;
    s32 textureWidth;
    s32 textureHeight;
    s32 lastSimulationTick;
};

/** @ghidraAddress USA: 0x800fcb88 */
void UpdateWavingPanelOscillators(WavingArtworkPanel *panel);

#endif
