#include "n64/runtime/interrupt.h"

u32 __osGetSR_800762DC(void) {
    u32 status;

    __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    return status;
}

void __osSetSR_800762E8(u32 status) {
    __asm__ volatile("mtc0 %0, $12" : : "r"(status));
}
