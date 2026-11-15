#include "random.h"

enum {
    BOUNDED_RANDOM_XOR_INCREMENT = 7,
    BOUNDED_RANDOM_ADD_DECREMENT = 0x5347,
    BOUNDED_RANDOM_ADD_XOR = 0x7c9f,
    BOUNDED_RANDOM_HALF_TURN_BITS = 15,
    BOUNDED_RANDOM_SIGN_MASK = 0x7fff
};

s16 GenerateBoundedGameRandom(s16 limit) {
    volatile u16 *xorState = &g_wBoundedRandomXorState;
    volatile u16 *addState = &g_wBoundedRandomAddState;
    s32 xorValue = *xorState;
    s32 addValue = *addState;
    s32 nextAddValue;
    s32 mixed = (xorValue ^ addValue) + BOUNDED_RANDOM_XOR_INCREMENT;
    s32 highBit = (u16)mixed >> BOUNDED_RANDOM_HALF_TURN_BITS;
    s32 shifted = mixed << 1;
    s32 rotated = shifted | highBit;
    s32 result = (rotated & BOUNDED_RANDOM_SIGN_MASK) % limit;

    nextAddValue = (addValue - BOUNDED_RANDOM_ADD_DECREMENT) ^ BOUNDED_RANDOM_ADD_XOR;
    *xorState = mixed;
    *addState = nextAddValue;
    *xorState = shifted;
    *addState = (u16)nextAddValue >> 1;
    *xorState = rotated;
    /* shortcut: target GCC emits the expected signed shift; use unsigned rotation when matching
     * allows it. */
    *addState = ((u16)nextAddValue >> 1) | (nextAddValue << BOUNDED_RANDOM_HALF_TURN_BITS);
    return result;
}
