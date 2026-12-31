#include "n64/monitor/mfs.h"

void CopyBetweenPiMappedByteRanges(volatile u8 *destination, volatile u8 *source, u32 count) {
    u8 value;

    while (count--) {
        value = ReadPiMappedByte(source++);
        WritePiMappedByte(destination++, value);
    }
}
