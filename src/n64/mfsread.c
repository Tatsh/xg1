#include "mfs.h"

u32 ReadMfsCmdReg(volatile u32 *reg) {
    while (*(volatile u32 *)0xA4600010 & 3) {
    }
    return *reg;
}
