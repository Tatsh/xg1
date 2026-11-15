#include "n64/resource.h"
#include "n64/wavingartwork.h"

void ReleaseWavingArtworkResources(WavingArtworkPanel *panel) {
    FreeMovableResourceHandle(panel->vertexAllocationHandle);
    if (panel->textureAllocationHandle != 0) {
        FreeMovableResourceHandle(panel->textureAllocationHandle);
    }
}
