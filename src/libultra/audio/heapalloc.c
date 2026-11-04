#include "audio.h"

void *alHeapDBAlloc(char *file, s32 line, ALHeap *heap, s32 count, s32 size) {
    register u32 byteCount;
    register u8 *result;

    byteCount = ((u32)count * (u32)size + AL_HEAP_ALIGNMENT - 1) & ~(AL_HEAP_ALIGNMENT - 1);
    result = 0;
    if (heap->current + byteCount <= heap->base + heap->length) {
        result = heap->current;
        heap->current += byteCount;
    }
    return result;
}
