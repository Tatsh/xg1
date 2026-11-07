#include "io.h"

#define AI_DMA_BUG_BOUNDARY 0x2000
#define AI_DMA_BUG_ADDRESS_MASK 0x3FFF

s32 osAiSetNextBuffer(void *buffer, u32 size) {
    u8 *adjustedBuffer;

    adjustedBuffer = buffer;
    if (g_bAiDmaAddressAdjustmentPending) {
        adjustedBuffer -= AI_DMA_BUG_BOUNDARY;
    }
    if ((((u32)(unsigned long)buffer + size) & AI_DMA_BUG_ADDRESS_MASK) == AI_DMA_BUG_BOUNDARY) {
        g_bAiDmaAddressAdjustmentPending = 1;
    } else {
        g_bAiDmaAddressAdjustmentPending = 0;
    }
    if (__osAiDeviceBusy()) {
        return -1;
    }
    AI_DRAM_ADDR_REG = osVirtualToPhysical(adjustedBuffer);
    AI_LEN_REG = size;
    return 0;
}
