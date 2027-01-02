#ifndef XG1_N64_RESOURCEALLOC_H
#define XG1_N64_RESOURCEALLOC_H

/**
 * @file
 * Work heap allocation of the compressed resource loaders.
 */

#include "common/memory.h"
#include "n64/race/racegraphicsbegin.h"
#include "n64/runtime/breakpoint.h"

/** Header sizes and alignment of resources loaded into the work heap. */
enum {
    RESOURCE_HEADER_DMA_BYTES = 16,    /*!< Bytes read first to obtain the decoded size. */
    RESOURCE_SIZE_WORD_BYTES = 4,      /*!< Bytes of the decoded size word before the stream. */
    RESOURCE_ALLOCATION_ALIGNMENT = 16 /*!< Alignment and minimum size of a heap allocation. */
};

/** Reserve aligned work heap space up to the depth buffer, trapping on overflow.
 * @param size Requested byte count, rounded up to 16 bytes.
 * @return Start of the reserved space, or null after a resumed breakpoint.
 */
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
