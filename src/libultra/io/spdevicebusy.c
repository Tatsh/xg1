#include "io.h"

s32 __osSpDeviceBusy(void) {
    register u32 status;

    status = SP_STATUS_REG;
    if (status & 0x1C) {
        return 1;
    }
    return 0;
}
