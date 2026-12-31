#include "n64/monitor/mfs.h"

void FillPiMappedMemoryBytes(volatile u8 *destination, u8 value, u32 count) {
    u32 word;

    while (count != 0 && ((unsigned long)destination & 3) != 0) {
        WritePiMappedByte(destination++, value);
        count--;
    }
    if (count >= sizeof(u32)) {
        word = ((u32)value << 24) | ((u32)value << 16) | ((u32)value << 8) | value;
        do {
            WriteMfsCmdReg((volatile u32 *)destination, word);
            count -= sizeof(u32);
            destination += sizeof(u32);
        } while (count >= sizeof(u32));
    }
    while (count != 0) {
        WritePiMappedByte(destination++, value);
        count--;
    }
}
