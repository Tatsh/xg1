#ifndef XG1_N64_RESOURCEALLOC_H
#define XG1_N64_RESOURCEALLOC_H

#include "common/memory.h"
#include "n64/race/racegraphicsbegin.h"
#include "n64/runtime/breakpoint.h"

enum {
    RESOURCE_HEADER_DMA_BYTES = 16,
    RESOURCE_SIZE_WORD_BYTES = 4,
    RESOURCE_ALLOCATION_ALIGNMENT = 16
};

/** Reserve aligned work heap space up to the depth buffer, trapping on overflow. */
static __inline__ void *AllocateResourceBytes(u32 size) {
    u8 *current = g_pWorkHeapCursor;
    u32 alignedSize = (size + RESOURCE_ALLOCATION_ALIGNMENT - 1) & -RESOURCE_ALLOCATION_ALIGNMENT;
    u8 *next = current + alignedSize;

    if ((s32)(unsigned long)g_awRaceDepthBuffer < (s32)(unsigned long)next) {
        N64_DEBUG_BREAK();
        return 0;
    }
    g_pWorkHeapCursor = next;
    return current;
}

#endif
