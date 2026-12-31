#include "n64/resource/romdma.h"

#include "n64/resource/resource.h"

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
