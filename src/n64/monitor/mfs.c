#include "n64/monitor/mfs.h"

void WriteMfsCmdReg(volatile u32 *reg, u32 value) {
    while (*(volatile u32 *)0xA4600010 & 3) {
    }
    *reg = value;
}
