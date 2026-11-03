#include "io.h"

s32 __osSiDeviceBusy(void) {
    register u32 status;

    status = SI_STATUS_REG;
    if (status & 3) {
        return 1;
    }
    return 0;
}
