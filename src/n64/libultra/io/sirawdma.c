#include "io.h"

s32 __osSiRawStartDma(s32 direction, void *dramAddress) {
    if (__osSiDeviceBusy()) {
        return -1;
    }
    if (direction == OS_WRITE) {
        osWritebackDCache(dramAddress, sizeof(OSPifRam));
    }
    SI_DRAM_ADDR_REG = osVirtualToPhysical(dramAddress);
    if (direction == OS_READ) {
        SI_PIF_ADDR_RD64B_REG = PIF_RAM_START;
    } else {
        SI_PIF_ADDR_WR64B_REG = PIF_RAM_START;
    }
    if (direction == OS_READ) {
        osInvalDCache(dramAddress, sizeof(OSPifRam));
    }
    return 0;
}
