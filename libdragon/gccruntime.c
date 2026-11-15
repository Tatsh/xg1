#include "common/libultra/include/ultratypes.h"

/* Helpers that GCC calls for code it does not expand inline. The 64-bit operations work on 32-bit
 * halves and shift 64-bit values only by constants, so the compiler does not turn them into calls
 * to themselves. */

#define HIGH(value) ((u32)((u64)(value) >> 32))
#define LOW(value) ((u32)(value))
#define JOIN(high, low) (((u64)(high) << 32) | (u32)(low))

void *memset(void *destination, int value, unsigned int size) {
    u8 *cursor = destination;

    while (size--) {
        *cursor++ = (u8)value;
    }
    return destination;
}

u64 __lshrdi3(u64 value, s32 shift) {
    u32 high = HIGH(value);
    u32 low = LOW(value);

    if (shift >= 32) {
        return JOIN(0, high >> (shift - 32));
    }
    if (shift > 0) {
        return JOIN(high >> shift, (low >> shift) | (high << (32 - shift)));
    }
    return value;
}

s64 __ashrdi3(s64 value, s32 shift) {
    s32 high = (s32)HIGH(value);
    u32 low = LOW(value);

    if (shift >= 32) {
        return (s64)JOIN(high >> 31, high >> (shift - 32));
    }
    if (shift > 0) {
        return (s64)JOIN(high >> shift, (low >> shift) | ((u32)high << (32 - shift)));
    }
    return value;
}

s64 __ashldi3(s64 value, s32 shift) {
    u32 high = HIGH(value);
    u32 low = LOW(value);

    if (shift >= 32) {
        return (s64)JOIN(low << (shift - 32), 0);
    }
    if (shift > 0) {
        return (s64)JOIN((high << shift) | (low >> (32 - shift)), low << shift);
    }
    return value;
}

static u64 DivideUnsigned64(u64 dividend, u64 divisor, u64 *remainder) {
    u64 rest = 0;
    u32 quotientHigh = 0;
    u32 quotientLow = 0;
    s32 bit;

    for (bit = 63; bit >= 0; bit--) {
        rest = JOIN((HIGH(rest) << 1) | (LOW(rest) >> 31),
                    (LOW(rest) << 1) |
                        ((bit >= 32 ? HIGH(dividend) >> (bit - 32) : LOW(dividend) >> bit) & 1));
        if (rest >= divisor) {
            rest -= divisor;
            if (bit >= 32) {
                quotientHigh |= 1U << (bit - 32);
            } else {
                quotientLow |= 1U << bit;
            }
        }
    }
    *remainder = rest;
    return JOIN(quotientHigh, quotientLow);
}

u64 __udivdi3(u64 dividend, u64 divisor) {
    u64 remainder;

    return DivideUnsigned64(dividend, divisor, &remainder);
}

u64 __umoddi3(u64 dividend, u64 divisor) {
    u64 remainder;

    DivideUnsigned64(dividend, divisor, &remainder);
    return remainder;
}

s64 __divdi3(s64 dividend, s64 divisor) {
    u64 remainder;
    u64 quotient = DivideUnsigned64(dividend < 0 ? -(u64)dividend : (u64)dividend,
                                    divisor < 0 ? -(u64)divisor : (u64)divisor,
                                    &remainder);

    return (dividend < 0) != (divisor < 0) ? -(s64)quotient : (s64)quotient;
}

s64 __moddi3(s64 dividend, s64 divisor) {
    u64 remainder;

    DivideUnsigned64(dividend < 0 ? -(u64)dividend : (u64)dividend,
                     divisor < 0 ? -(u64)divisor : (u64)divisor,
                     &remainder);
    return dividend < 0 ? -(s64)remainder : (s64)remainder;
}
