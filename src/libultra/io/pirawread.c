#include "io.h"

s32 osPiRawReadIo(u32 deviceOffset, u32 *value) {
    register u32 status;

    status = PI_STATUS_REG;
    while (status & (PI_STATUS_IO_BUSY | PI_STATUS_DMA_BUSY)) {
        status = PI_STATUS_REG;
    }
    *value = *(volatile u32 *)(unsigned long)((u32)(unsigned long)g_pRomBaseAddress | deviceOffset |
                                              K1BASE);
    return 0;
}
