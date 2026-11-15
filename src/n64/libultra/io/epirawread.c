#include "n64/libultra/include/io.h"

s32 osEPiRawReadIo(OSPiHandle *handle, u32 deviceAddress, u32 *data) {
    register u32 status;

    status = PI_STATUS_REG;
    while (status & (PI_STATUS_IO_BUSY | PI_STATUS_DMA_BUSY)) {
        status = PI_STATUS_REG;
    }
    *data = *(volatile u32 *)(unsigned long)(handle->baseAddress | deviceAddress | K1BASE);
    return 0;
}
