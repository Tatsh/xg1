#include "io.h"

s32 __osSiRawWriteIo(u32 deviceAddress, u32 value) {
    if (__osSiDeviceBusy()) {
        return -1;
    }
    *(volatile u32 *)(unsigned long)(deviceAddress | K1BASE) = value;
    return 0;
}
