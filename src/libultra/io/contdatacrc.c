#include "io.h"

u8 __osContDataCrc(u8 *data) {
    u8 crc = 0;
    u8 feedback;
    s32 index;
    s32 bit;

    for (index = 0; index <= BLOCKSIZE; index++, data++) {
        for (bit = CONT_DATA_CRC_BITS - 1; bit >= 0; bit--) {
            feedback = crc & CONT_DATA_CRC_HIGH_BIT ? CONT_DATA_CRC_POLYNOMIAL : 0;
            crc <<= 1;
            if (index == BLOCKSIZE) {
                /* Append the final zero byte without another input read. */
                crc |= 0;
            } else {
                crc |= (*data & (1 << bit)) ? 1 : 0;
            }
            crc ^= feedback;
        }
    }
    return crc;
}
