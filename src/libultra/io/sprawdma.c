#include "io.h"

s32 __osSpRawStartDma(s32 direction, u32 spAddress, void *dramAddress, u32 size) {
    if (__osSpDeviceBusy()) {
        return -1;
    }
    SP_MEM_ADDR_REG = spAddress;
    SP_DRAM_ADDR_REG = osVirtualToPhysical(dramAddress);
    if (direction == OS_READ) {
        SP_WR_LEN_REG = size - 1;
    } else {
        SP_RD_LEN_REG = size - 1;
    }
    return 0;
}
