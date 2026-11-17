#include "common/memory.h"
#include "n64/breakpoint.h"
#include "n64/libultra/include/cache.h"
#include "n64/libultra/include/os.h"
#include "n64/lzhuf.h"
#include "n64/racegraphicsbegin.h"
#include "n64/resource.h"

enum {
    LZHUF_RESOURCE_HEADER_DMA_BYTES = 16,
    LZHUF_RESOURCE_SIZE_WORD_BYTES = 4,
    LZHUF_RESOURCE_ALLOCATION_ALIGNMENT = 16
};

void *LoadLzhufResourceIntoHeap(u32 romAddress) {
    OSIoMesg transfer;
    OSMesg message;
    u8 *destination;
    u8 *current;
    u8 *next;
    s32 decodedSize;

    current = g_pWorkHeapCursor;
    if ((s32)(unsigned long)g_awRaceDepthBuffer <
        (s32)(unsigned long)&current[LZHUF_RESOURCE_HEADER_DMA_BYTES]) {
        N64_DEBUG_BREAK();
        destination = 0;
    } else {
        g_pWorkHeapCursor = &current[LZHUF_RESOURCE_HEADER_DMA_BYTES];
        destination = current;
    }
    osInvalDCache(destination, LZHUF_RESOURCE_HEADER_DMA_BYTES);
    osPiStartDma(&transfer,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 romAddress,
                 destination,
                 LZHUF_RESOURCE_HEADER_DMA_BYTES,
                 &g_adPiDmaCompletionQueue);
    osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
    decodedSize = *(s32 *)destination;
    if (decodedSize < LZHUF_RESOURCE_ALLOCATION_ALIGNMENT) {
        next = (u8 *)g_pWorkHeapCursor + LZHUF_RESOURCE_ALLOCATION_ALIGNMENT;
        if ((s32)(unsigned long)g_awRaceDepthBuffer < (s32)(unsigned long)next) {
            N64_DEBUG_BREAK();
        } else {
            g_pWorkHeapCursor = next;
        }
    } else {
        next = (u8 *)g_pWorkHeapCursor + ((decodedSize - 1) & -LZHUF_RESOURCE_ALLOCATION_ALIGNMENT);
        if ((s32)(unsigned long)g_awRaceDepthBuffer < (s32)(unsigned long)next) {
            N64_DEBUG_BREAK();
        } else {
            g_pWorkHeapCursor = next;
        }
    }
    DecompressLzhufRomStream(romAddress + LZHUF_RESOURCE_SIZE_WORD_BYTES, destination, decodedSize);
    return destination;
}
