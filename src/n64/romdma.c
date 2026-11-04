#include "romdma.h"

#include "common/lzhuf.h"
#include "common/resource.h"

enum { LZHUF_SIZE_DMA_BYTES = 16 };

s32 ReadRomDmaBlocking(u32 romAddress, void *destination, u32 size) {
    OSIoMesg transfer;
    OSMesg message;

    osInvalDCache(destination, size);
    osPiStartDma(&transfer,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 romAddress,
                 destination,
                 size,
                 &g_adPiDmaCompletionQueue);
    return osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
}

void LoadLzhufResourceToBuffer(u32 romAddress, u32 *destination) {
    OSIoMesg transfer;
    OSMesg message;

    osInvalDCache(destination, LZHUF_SIZE_DMA_BYTES);
    osPiStartDma(&transfer,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 romAddress,
                 destination,
                 LZHUF_SIZE_DMA_BYTES,
                 &g_adPiDmaCompletionQueue);
    osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
    DecompressLzhufRomStream(romAddress + sizeof(u32), destination, *destination);
}
