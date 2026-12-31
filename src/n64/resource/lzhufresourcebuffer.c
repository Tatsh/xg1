#include "n64/resource/lzhuf.h"
#include "n64/resource/resource.h"
#include "n64/resource/romdma.h"

enum { LZHUF_SIZE_DMA_BYTES = 16 };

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
