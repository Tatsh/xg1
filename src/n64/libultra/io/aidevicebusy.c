#include "io.h"

s32 __osAiDeviceBusy(void) {
    register u32 status;

    status = AI_STATUS_REG;
    if (status & 0x80000000) {
        return 1;
    }
    return 0;
}
