#include "n64/monitor/mfs.h"

void CopyPiMappedBytesToRam(volatile u8 *source, u8 *destination, u32 count) {
    u32 value;

    while (count && ((unsigned long)source & 3)) {
        *destination++ = ReadPiMappedByte(source++);
        count--;
    }
    while (count >= sizeof(u32)) {
        value = ReadMfsCmdReg((volatile u32 *)source);
        *destination++ = value >> 24;
        *destination++ = value >> 16;
        *destination++ = value >> 8;
        *destination++ = value;
        source += sizeof(u32);
        count -= sizeof(u32);
    }
    while (count != 0) {
        *destination++ = ReadPiMappedByte(source++);
        count--;
    }
}
