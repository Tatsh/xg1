#include "n64/monitor/mfs.h"

void StoreByteThroughAlignedRamWord(u8 *address, u32 value) {
    u32 shift;
    u32 *word;
    u32 mask;

    shift = (~(unsigned long)address & 3) << 3;
    word = (u32 *)((unsigned long)address & ~3UL);
    mask = 0xFFU << shift;
    *word = (*word & ~mask) | ((value & 0xFF) << shift);
}
