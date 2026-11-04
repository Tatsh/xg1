#include "mfs.h"

u32 ReadPiMappedByte(volatile u8 *address) {
    u32 shift;

    shift = (~(unsigned long)address & 3) << 3;
    return (ReadMfsCmdReg((volatile u32 *)((unsigned long)address & ~3UL)) >> shift) & 0xFF;
}

void WritePiMappedByte(volatile u8 *address, u8 value) {
    u32 shift;
    u32 original;

    shift = (~(unsigned long)address & 3) << 3;
    address = (volatile u8 *)((unsigned long)address & ~3UL);
    original = ReadMfsCmdReg((volatile u32 *)address);
    WriteMfsCmdReg((volatile u32 *)address,
                   (original & ~(0xFFU << shift)) | ((value & 0xFFU) << shift));
}
