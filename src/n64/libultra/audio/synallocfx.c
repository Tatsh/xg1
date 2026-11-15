#include "audio.h"

ALFxRef
alSynAllocFX(ALSynth *synthesizer, register s16 bus, ALSynConfig *configuration, ALHeap *heap) {
    alFxNew(&synthesizer->auxiliaryBus[bus].effect[0], configuration, heap);
    alFxParam(&synthesizer->auxiliaryBus[bus].effect[0],
              AL_FILTER_SET_SOURCE,
              &synthesizer->auxiliaryBus[bus].bus);
    alMainBusParam(synthesizer->mainBus,
                   AL_FILTER_ADD_SOURCE,
                   (ALFilter *)&synthesizer->auxiliaryBus[bus].effect[0]);
    return &synthesizer->auxiliaryBus[bus].effect[0];
}
