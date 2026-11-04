#include "checksum.h"

#define CHECKSUM_INITIAL_VALUE 27U
#define CHECKSUM_MASK_INCREMENT 5U
#define CHECKSUM_MASK_MULTIPLIER 21U
#define CHECKSUM_MASK_BYTE_SHIFT 9
#define CHECKSUM_WEIGHT_PERIOD 17

u32 CalculateScrambledByteChecksum(const u8 *data, u32 length) {
    u32 checksum = CHECKSUM_INITIAL_VALUE;
    s32 shift = 0;
    s32 maskState = 0;
    u8 byte;
    u32 mask;

    while (length--) {
        byte = *data++;
        mask = (maskState >> CHECKSUM_MASK_BYTE_SHIFT) & 0xFF;
        maskState = (s32)((u32)maskState + CHECKSUM_MASK_INCREMENT);
        maskState = (s32)((u32)maskState * CHECKSUM_MASK_MULTIPLIER);
        checksum += (byte ^ mask) << shift;
        if (++shift >= CHECKSUM_WEIGHT_PERIOD) {
            shift = 0;
        }
    }
    return checksum;
}
