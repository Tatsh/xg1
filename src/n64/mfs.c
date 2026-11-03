#include "mfs.h"

void StoreByteThroughAlignedRamWord(u8 *address, u32 value) {
    u32 shift;
    u32 *word;
    u32 mask;

    shift = (~(unsigned long)address & 3) << 3;
    word = (u32 *)((unsigned long)address & ~3UL);
    mask = 0xFFU << shift;
    *word = (*word & ~mask) | ((value & 0xFF) << shift);
}

void WriteMfsCmdReg(volatile u32 *reg, u32 value) {
    while (*(volatile u32 *)0xA4600010 & 3) {
    }
    *reg = value;
}
