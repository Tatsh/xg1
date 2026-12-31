#include "common/memory.h"
#include "n64/frontend/wavingartwork.h"
#include "n64/resource/resource.h"

void InitializeWavingArtworkPanel(WavingArtworkPanel *panel,
                                  u32 resourceIndex,
                                  s32 imageIndex,
                                  s32 useArena) {
    s32 channel;
    s32 age;
    u16 handle;

    panel->phaseRate = WAVING_ARTWORK_INITIAL_RATE;
    panel->displacementScale = WAVING_ARTWORK_INITIAL_RATE;
    panel->phaseVariationRate = WAVING_ARTWORK_INITIAL_RATE;
    for (channel = 0; channel < WAVING_ARTWORK_WAVE_CHANNEL_COUNT; channel++) {
        for (age = 0; age < WAVING_ARTWORK_HISTORY_COUNT; age++) {
            panel->displacementHistory[age][channel] = 0.0f;
        }
    }
    panel->wavePhase = 0.0f;
    panel->variationPhase = 0.0f;
    panel->componentPhases[0] = 0.0f;
    panel->componentPhases[1] = 0.0f;
    panel->componentPhases[2] = 0.0f;
    if (useArena) {
        panel->vertexAllocationHandle = 0;
        panel->vertices = AllocateMainResourceArena(WAVING_ARTWORK_VERTEX_BANK_COUNT *
                                                    sizeof(WavingArtworkVertexBank));
    } else {
        handle = AllocateMovableResourceHandle(WAVING_ARTWORK_VERTEX_BANK_COUNT *
                                               sizeof(WavingArtworkVertexBank));
        panel->vertexAllocationHandle = handle;
        panel->vertices = GetResourceHandlePointer(handle);
    }
    if (resourceIndex) {
        handle = LoadResourceWithMovableHandle(resourceIndex);
        panel->textureAllocationHandle = handle;
        SelectWavingPanelTexture(panel, GetResourceHandlePointer(handle), imageIndex);
    } else {
        panel->textureAllocationHandle = 0;
        panel->textureWidth = 0;
        panel->textureHeight = 0;
    }
}
