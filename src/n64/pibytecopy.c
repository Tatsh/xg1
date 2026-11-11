#include "mfs.h"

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

void CopyBetweenPiMappedByteRanges(volatile u8 *destination, volatile u8 *source, u32 count) {
    u8 value;

    while (count--) {
        value = ReadPiMappedByte(source++);
        WritePiMappedByte(destination++, value);
    }
}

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
