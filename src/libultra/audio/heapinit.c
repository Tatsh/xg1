#include "audio.h"

void alHeapInit(ALHeap *heap, u8 *base, u32 length) {
    u32 adjustment;

    adjustment = 16 - ((unsigned long)base & 15);
    if (adjustment != 16) {
        heap->base = base + adjustment;
    } else {
        heap->base = base;
    }
    heap->current = heap->base;
    heap->length = length;
    heap->allocationCount = 0;
}
