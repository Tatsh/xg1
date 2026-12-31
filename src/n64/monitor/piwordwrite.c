#include "n64/monitor/mfs.h"

void WriteRamBufferThroughPiWords(volatile u8 *destination, const u8 *source, u32 count) {
    volatile u32 *wordAddress;

    while (count && ((unsigned long)destination & (sizeof(u32) - 1))) {
        WritePiMappedByte(destination++, *source++);
        count--;
    }
    while (count >= sizeof(u32)) {
        wordAddress = (volatile u32 *)destination;
        destination += sizeof(u32);
        WriteMfsCmdReg(wordAddress,
                       ((u32)source[0] << 24) | ((u32)source[1] << 16) | ((u32)source[2] << 8) |
                           source[3]);
        source += sizeof(u32);
        count -= sizeof(u32);
    }
    while (count != 0) {
        WritePiMappedByte(destination++, *source++);
        count--;
    }
}
