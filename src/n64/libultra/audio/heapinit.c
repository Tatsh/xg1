#include "audio.h"

void alHeapInit(ALHeap *heap, u8 *base, u32 length) {
    u32 adjustment;

    adjustment = AL_HEAP_ALIGNMENT - ((unsigned long)base & (AL_HEAP_ALIGNMENT - 1));
    if (adjustment != AL_HEAP_ALIGNMENT) {
        heap->base = base + adjustment;
    } else {
        heap->base = base;
    }
    heap->current = heap->base;
    heap->length = length;
    heap->allocationCount = 0;
}
