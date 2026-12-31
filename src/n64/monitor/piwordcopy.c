#include "n64/monitor/mfs.h"

void CopyPiMappedBytesUsingWordStores(volatile u8 *source, u8 *destination, u32 count) {
    u32 value;

    while (count && ((unsigned long)source & (sizeof(u32) - 1))) {
        StoreByteThroughAlignedRamWord(destination++, (u8)ReadPiMappedByte(source++));
        count--;
    }
    while (count >= sizeof(u32)) {
        value = ReadMfsCmdReg((volatile u32 *)source);
        StoreByteThroughAlignedRamWord(destination++, value >> 24);
        StoreByteThroughAlignedRamWord(destination++, (u8)(value >> 16));
        StoreByteThroughAlignedRamWord(destination++, (u8)(value >> 8));
        StoreByteThroughAlignedRamWord(destination++, (u8)value);
        source += sizeof(u32);
        count -= sizeof(u32);
    }
    while (count != 0) {
        StoreByteThroughAlignedRamWord(destination++, (u8)ReadPiMappedByte(source++));
        count--;
    }
}
