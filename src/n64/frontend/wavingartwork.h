#ifndef XG1_N64_WAVINGARTWORK_H
#define XG1_N64_WAVINGARTWORK_H

/**
 * @file
 * Waving artwork panel allocation, its oscillators and vertex banks, and its texture selection.
 */

#include "n64/frontend/menuentry.h"
#include "n64/libultra/include/gbi.h"

/** History and mesh dimensions for waving menu artwork. */
enum {
    WAVING_ARTWORK_HISTORY_COUNT = 64,     /*!< Retained simulation samples per channel. */
    WAVING_ARTWORK_WAVE_CHANNEL_COUNT = 5, /*!< Independent displacement channels, one per row. */
    WAVING_ARTWORK_VERTEX_BANK_COUNT = 2,  /*!< Consecutive mesh banks allocated per panel. */
    WAVING_ARTWORK_VERTEX_ROWS = 5,        /*!< Rows in each mesh bank. */
    WAVING_ARTWORK_VERTEX_COLUMNS = 8      /*!< Columns in each mesh bank. */
};

/** Phase period in radians; phase wrapping subtracts at most one revolution. */
#define WAVING_ARTWORK_PHASE_PERIOD 6.283185307179586

/** Initial scale for phase progression and mesh displacement. */
#define WAVING_ARTWORK_INITIAL_RATE 1.0f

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

/**
 * Initialise a complete panel and allocate two consecutive vertex banks.
 * Clear history and component/shared phases; oscillator scales start at one. A nonzero resource
 * index loads and selects an image. Without a resource, width and height become zero, while cached
 * pixel and palette pointers remain untouched. The simulation tick is also preserved.
 * @param panel Writable complete panel allocation.
 * @param resourceIndex Resource archive index, or zero to defer texture selection.
 * @param imageIndex Image index within a nonzero resource.
 * @param useArena Nonzero allocates vertices from the main arena; zero uses a movable handle.
 * @pre The selected allocator has sufficient storage; a nonzero resource index is valid.
 * @ghidraAddress USA: 0x800fc9f8
 */
void InitializeWavingArtworkPanel(WavingArtworkPanel *panel,
                                  u32 resourceIndex,
                                  s32 imageIndex,
                                  s32 useArena);
/**
 * Release the vertex handle and any nonzero texture resource handle without clearing panel data.
 * @param panel Readable complete panel with initialised allocation handles.
 * @ghidraAddress USA: 0x800fcb00
 */
void ReleaseWavingArtworkResources(WavingArtworkPanel *panel);
/**
 * Select cached pixels, palette, width, and height from a texture resource image record.
 * @param panel Writable complete panel.
 * @param resource Readable resource base with 24-byte image records and relative data offsets.
 * @param imageIndex Valid image-record index; bounds are not checked.
 * @pre Image and palette payloads have eight-byte headers; image width and height are unsigned
 * 16-bit values at the image payload start. The resource remains allocated while the panel uses it.
 * @ghidraAddress USA: 0x800fcb44
 */
void SelectWavingPanelTexture(WavingArtworkPanel *panel, void *resource, s32 imageIndex);

#endif
