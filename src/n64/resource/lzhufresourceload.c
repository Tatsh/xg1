#include "n64/libultra/include/cache.h"
#include "n64/libultra/include/os.h"
#include "n64/resource/lzhuf.h"
#include "n64/resource/resource.h"
#include "n64/resource/resourcealloc.h"

void *LoadLzhufResourceIntoHeap(u32 romAddress) {
    OSIoMesg transfer;
    OSMesg message;
    u8 *destination;
    s32 decodedSize;
    u32 headerAddress = romAddress;

    destination = AllocateResourceBytes(RESOURCE_HEADER_DMA_BYTES);
    osInvalDCache(destination, RESOURCE_HEADER_DMA_BYTES);
    osPiStartDma(&transfer,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 headerAddress,
                 destination,
                 RESOURCE_HEADER_DMA_BYTES,
                 &g_adPiDmaCompletionQueue);
    osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
    decodedSize = *(s32 *)destination;
    if (decodedSize < RESOURCE_ALLOCATION_ALIGNMENT) {
        AllocateResourceBytes(RESOURCE_ALLOCATION_ALIGNMENT);
    } else {
        AllocateResourceBytes(decodedSize - RESOURCE_HEADER_DMA_BYTES);
    }
    DecompressLzhufRomStream(romAddress + RESOURCE_SIZE_WORD_BYTES, destination, decodedSize);
    return destination;
}
