#include "interrupt.h"

u32 __osDisableInt(void) {
    u32 status;

    status = __osGetSR();
    __osSetSR(status & ~1U);
    return status & 1;
}

void __osRestoreInt(u32 mask) {
    __osSetSR(__osGetSR() | mask);
}
