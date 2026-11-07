#include "n64/libultra/include/wavetable.h"

void alLoadNew(ALLoadFilter *filter, ALDmaFactory *dmaFactory, ALHeap *heap) {
    alFilterNew(&filter->filter, alAdpcmPull, alLoadParam, AL_ADPCM);
    filter->state = alHeapDBAlloc(0, 0, heap, 1, sizeof(ADPCM_STATE));
    filter->loopState = alHeapDBAlloc(0, 0, heap, 1, sizeof(ADPCM_STATE));
    filter->dmaProcedure = dmaFactory(&filter->dmaState);
    filter->lastSample = 0;
    filter->first = A_INIT;
    filter->inputMemory = 0;
}
