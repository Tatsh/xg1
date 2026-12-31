#include "n64/monitor/mfs.h"

u32 ReadMfsCmdReg(volatile u32 *reg) {
    while (*(volatile u32 *)0xA4600010 & 3) {
    }
    return *reg;
}

void BusyWaitIterations(s32 count) {
    g_nSpinDelayCounter = 0;
    while (g_nSpinDelayCounter < count) {
        g_nSpinDelayCounter++;
    }
}
