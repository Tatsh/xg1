#include "common/memory.h"
#include "n64/breakpoint.h"
#include "n64/libultra/include/cache.h"
#include "n64/libultra/include/os.h"
#include "n64/lzss.h"
#include "n64/racegraphicsbegin.h"
#include "n64/resource.h"

enum {
    LZSS_RESOURCE_HEADER_DMA_BYTES = 16,
    LZSS_RESOURCE_SIZE_WORD_BYTES = 4,
    LZSS_RESOURCE_ALLOCATION_ALIGNMENT = 16
};

static __inline__ void *AllocateResourceBytes(u32 size) {
    u8 *current = g_pWorkHeapCursor;
    u32 alignedSize =
        (size + LZSS_RESOURCE_ALLOCATION_ALIGNMENT - 1) & -LZSS_RESOURCE_ALLOCATION_ALIGNMENT;
    u8 *next = current + alignedSize;

    if ((s32)(unsigned long)g_awRaceDepthBuffer < (s32)(unsigned long)next) {
        N64_DEBUG_BREAK();
        return 0;
    }
    g_pWorkHeapCursor = next;
    return current;
}

void *LoadLzssResourceIntoHeap(u32 romAddress) {
    OSIoMesg transfer;
    OSMesg message;
    u8 *destination;
    s32 decodedSize;
    u32 headerAddress = romAddress;

    destination = AllocateResourceBytes(LZSS_RESOURCE_HEADER_DMA_BYTES);
    osInvalDCache(destination, LZSS_RESOURCE_HEADER_DMA_BYTES);
    osPiStartDma(&transfer,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 headerAddress,
                 destination,
                 LZSS_RESOURCE_HEADER_DMA_BYTES,
                 &g_adPiDmaCompletionQueue);
    osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
    decodedSize = *(s32 *)destination;
    if (decodedSize < LZSS_RESOURCE_ALLOCATION_ALIGNMENT) {
        AllocateResourceBytes(LZSS_RESOURCE_ALLOCATION_ALIGNMENT);
    } else {
        AllocateResourceBytes(decodedSize - LZSS_RESOURCE_HEADER_DMA_BYTES);
    }
    DecompressLzssRomStream(romAddress + LZSS_RESOURCE_SIZE_WORD_BYTES, destination, decodedSize);
    return destination;
}
