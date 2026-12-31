#include "n64/frontend/wavingartwork.h"
#include "n64/resource/resource.h"

void ReleaseWavingArtworkResources(WavingArtworkPanel *panel) {
    FreeMovableResourceHandle(panel->vertexAllocationHandle);
    if (panel->textureAllocationHandle != 0) {
        FreeMovableResourceHandle(panel->textureAllocationHandle);
    }
}
