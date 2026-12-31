#include "n64/runtime/interrupt.h"

#include "n64/monitor/mfs.h"

u32 __osDisableInt_800750D0(void) {
    u32 status;

    status = __osGetSR();
    __osSetSR(status & ~1U);
    return status & 1;
}

void __osRestoreInt_80075108(u32 mask) {
    __osSetSR(__osGetSR() | mask);
}
