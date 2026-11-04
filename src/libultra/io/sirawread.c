#include "io.h"

s32 __osSiRawReadIo(u32 deviceAddress, u32 *value) {
    if (__osSiDeviceBusy()) {
        return -1;
    }
    *value = *(volatile u32 *)(unsigned long)(deviceAddress | K1BASE);
    return 0;
}
