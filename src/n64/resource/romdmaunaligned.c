#include "n64/libultra/include/cache.h"
#include "n64/resource/resource.h"
#include "n64/resource/romdma.h"

enum { ROM_DMA_UNALIGNED_OFFSET_MASK = ROM_DMA_UNALIGNED_BLOCK_BYTES - 1 };

void ReadUnalignedRomDmaBlocking(u32 romAddress, void *destination, s32 size) {
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
    register s32 remaining __asm__("$18") = size;
#else
    s32 remaining = size;
#endif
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
        end = remaining + offset;
        if (end <= ROM_DMA_UNALIGNED_BLOCK_BYTES) {
            for (index = offset; index < end; index++) {
                *output++ = g_abRomDmaAlignmentBuffer[index];
            }
            return;
        }
        for (index = offset; index < ROM_DMA_UNALIGNED_BLOCK_BYTES; index++) {
            *output++ = g_abRomDmaAlignmentBuffer[index];
            remaining--;
            romAddress++;
        }
        osWritebackDCacheAll();
    }
    osInvalDCache(output, remaining);
    osPiStartDma(&transfer,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 romAddress,
                 output,
                 remaining,
                 &g_adPiDmaCompletionQueue);
    osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
}
