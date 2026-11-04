#include "io.h"

s32 osPiRawStartDma(s32 direction, u32 deviceAddress, void *dramAddress, u32 size) {
    register u32 status;

    status = PI_STATUS_REG;
    while (status & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
        status = PI_STATUS_REG;
    }
    PI_DRAM_ADDR_REG = osVirtualToPhysical(dramAddress);
    PI_CART_ADDR_REG = KDM_TO_PHYS((unsigned long)g_pRomBaseAddress | deviceAddress);
    switch (direction) {
    case OS_READ:
        PI_WR_LEN_REG = size - 1;
        break;
    case OS_WRITE:
        PI_RD_LEN_REG = size - 1;
        break;
    default:
        return -1;
    }
    return 0;
}
