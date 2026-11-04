#include "io.h"

u8 __osContAddressCrc(u16 address) {
    u8 remainder = 0;
    u8 feedback;
    s32 bit;

    for (bit = 0; bit < CONT_ADDRESS_BITS + CONT_ADDRESS_CRC_BITS; bit++) {
        if (remainder & (1 << (CONT_ADDRESS_CRC_BITS - 1))) {
            feedback = CONT_ADDRESS_CRC_POLYNOMIAL;
        } else {
            feedback = 0;
        }
        remainder <<= 1;
        remainder |= (u8)((address & (1 << (CONT_ADDRESS_BITS - 1))) ? 1 : 0);
        address <<= 1;
        remainder ^= feedback;
    }
    return remainder & ((1 << CONT_ADDRESS_CRC_BITS) - 1);
}
