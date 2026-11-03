#include "io.h"

s32 __osSpSetPc(u32 pc) {
    register u32 status;

    status = SP_STATUS_REG;
    if (!(status & 1)) {
        return -1;
    }
    SP_PC_REG = pc;
    return 0;
}
