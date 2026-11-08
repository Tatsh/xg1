#ifndef XG1_WAVINGARTWORK_H
#define XG1_WAVINGARTWORK_H

#include "gbi.h"
#include "menuentry.h"

/** History and mesh dimensions for waving menu artwork. */
enum {
    WAVING_ARTWORK_HISTORY_COUNT = 64,     /*!< Retained simulation samples per channel. */
    WAVING_ARTWORK_WAVE_CHANNEL_COUNT = 5, /*!< Independent displacement channels, one per row. */
    WAVING_ARTWORK_VERTEX_ROWS = 5,        /*!< Rows in each mesh bank. */
    WAVING_ARTWORK_VERTEX_COLUMNS = 8      /*!< Columns in each mesh bank. */
};

/** Phase period in radians; phase wrapping subtracts at most one revolution. */
#define WAVING_ARTWORK_PHASE_PERIOD 6.283185307179586

/** One 40-vertex mesh; allocations provide two consecutive graphics banks. */
typedef Vtx WavingArtworkVertexBank[WAVING_ARTWORK_VERTEX_ROWS][WAVING_ARTWORK_VERTEX_COLUMNS];

/** Full 0x53c-byte waving artwork allocation with history, oscillator, and texture data. */
struct WavingArtworkPanel {
    f32 displacementHistory[WAVING_ARTWORK_HISTORY_COUNT]
                           [WAVING_ARTWORK_WAVE_CHANNEL_COUNT]; /*!< Newest samples first. */
    f32 phaseRate;          /*!< Wave increment scale, initially one. */
    f32 displacementScale;  /*!< Rendered displacement multiplier, initially one. */
    f32 phaseVariationRate; /*!< Component and modulation increment scale, initially one. */
    f32 componentPhases[3]; /*!< Three component phases in radians, initially zero. */
    f32 wavePhase;          /*!< Shared nested-sine phase in radians, never wrapped here. */
    f32 variationPhase;     /*!< Phase modulating the shared wave increment, in radians. */
    WavingArtworkVertexBank *vertices; /*!< Two graphics banks allocated together. */
    u16 vertexAllocationHandle;        /*!< Movable vertex handle, or zero for arena allocation. */
    u16 textureAllocationHandle; /*!< Loaded texture resource handle, or zero without a resource. */
    u8 *texturePixels;           /*!< Selected indexed image, or null for untextured rendering. */
    u16 *texturePalette;         /*!< Selected 256-entry RGBA16 palette. */
    s32 textureWidth;            /*!< Selected image width in texels. */
    s32 textureHeight;           /*!< Selected image height in texels. */
    s32 lastSimulationTick;      /*!< Last simulation tick advanced by the rendering caller. */
};

/**
 * Shift all five histories and generate new samples before advancing oscillator phases.
 * Variation rates above 0.001 advance scaled phases and subtract one period on overflow.
 * Lower rates advance only positive phases above 0.001 and reset each overflowing phase to zero.
 * The shared wave phase is not wrapped. Intermediate assignments round to single precision.
 * @param panel Writable initialised panel; mesh and texture members are not accessed.
 * @ghidraAddress USA: 0x800fcb88
 */
void UpdateWavingPanelOscillators(WavingArtworkPanel *panel);

#endif
