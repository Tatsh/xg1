#include "interrupt.h"

u32 __osDisableInt_800750D0(void) {
    u32 status;

    status = __osGetSR_800762DC();
    __osSetSR_mfs(status & ~1U);
    return status & 1;
}

void __osRestoreInt_80075108(u32 mask) {
    __osSetSR_mfs(__osGetSR_800762DC() | mask);
}
