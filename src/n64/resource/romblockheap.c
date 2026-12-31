#include "common/memory.h"
#include "n64/libultra/include/cache.h"
#include "n64/libultra/include/os.h"
#include "n64/race/racegraphicsbegin.h"
#include "n64/resource/resource.h"
#include "n64/resource/romdma.h"
#include "n64/runtime/breakpoint.h"

enum { ROM_BLOCK_HEAP_ALIGNMENT = 16 };

void *LoadRomBlockIntoHeap(u32 romAddress, u32 size) {
    OSIoMesg transfer;
    OSMesg message;
    u8 *current;
    u8 *next;
    u8 *destination;
    u32 allocationBytes;

    allocationBytes = (size + ROM_BLOCK_HEAP_ALIGNMENT - 1) & -ROM_BLOCK_HEAP_ALIGNMENT;
    current = g_pWorkHeapCursor;
    next = current + allocationBytes;
    if ((s32)(unsigned long)g_awRaceDepthBuffer < (s32)(unsigned long)next) {
        N64_DEBUG_BREAK();
        destination = 0;
    } else {
        g_pWorkHeapCursor = next;
        destination = current;
    }
    osInvalDCache(destination, size);
    osPiStartDma(&transfer,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 romAddress,
                 destination,
                 size,
                 &g_adPiDmaCompletionQueue);
    osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
    return destination;
}
