#include "n64/libultra/include/cache.h"
#include "n64/resource.h"
#include "n64/romdma.h"

enum { ROM_DMA_UNALIGNED_OFFSET_MASK = ROM_DMA_UNALIGNED_BLOCK_BYTES - 1 };

void ReadUnalignedRomDmaBlocking(u32 romAddress, void *destination, s32 size) {
    OSIoMesg transfer;
    OSMesg message;
    s32 offset = romAddress & ROM_DMA_UNALIGNED_OFFSET_MASK;
    u8 *output = destination;
    s32 end;
    s32 index;

    if (offset) {
        osInvalDCache(g_abRomDmaAlignmentBuffer, ROM_DMA_UNALIGNED_BLOCK_BYTES);
        osPiStartDma(&transfer,
                     OS_MESG_PRI_NORMAL,
                     OS_READ,
                     romAddress & ~ROM_DMA_UNALIGNED_OFFSET_MASK,
                     g_abRomDmaAlignmentBuffer,
                     ROM_DMA_UNALIGNED_BLOCK_BYTES,
                     &g_adPiDmaCompletionQueue);
        osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
        end = size + offset;
        if (end <= ROM_DMA_UNALIGNED_BLOCK_BYTES) {
            for (index = offset; index < end; index++) {
                *output++ = g_abRomDmaAlignmentBuffer[index];
            }
            return;
        }
        for (index = offset; index < ROM_DMA_UNALIGNED_BLOCK_BYTES; index++) {
            *output++ = g_abRomDmaAlignmentBuffer[index];
            romAddress++;
            size--;
        }
        osWritebackDCacheAll();
    }
    osInvalDCache(output, size);
    osPiStartDma(&transfer,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 romAddress,
                 output,
                 size,
                 &g_adPiDmaCompletionQueue);
    osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
}
