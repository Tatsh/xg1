#include "n64/monitor/mfs.h"

u32 ReadPiMappedByte(volatile u8 *address) {
    u32 shift;

    shift = (~(unsigned long)address & 3) << 3;
    return (ReadMfsCmdReg((volatile u32 *)((unsigned long)address & ~3UL)) >> shift) & 0xFF;
}
