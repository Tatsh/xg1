#include "ll.h"

u64 __ull_rshift(u64 value, u64 amount) {
    return value >> amount;
}

u64 __ull_rem_80091DEC(u64 value, u64 divisor) {
    return value % divisor;
}

u64 __ull_div(u64 value, u64 divisor) {
    return value / divisor;
}

s64 __ll_lshift(s64 value, s64 amount) {
    return (u64)value << amount;
}

u64 __ull_rem_80091E90(u64 value, u64 divisor) {
    return value % divisor;
}

s64 __ll_div(s64 value, s64 divisor) {
    return value / divisor;
}

s64 __ll_mul(s64 first, s64 second) {
    return (u64)first * (u64)second;
}

s64 __ll_mod(s64 value, s64 divisor) {
    s64 remainder = value % divisor;

    if ((remainder < 0 && divisor > 0) || (remainder > 0 && divisor < 0)) {
        remainder += divisor;
    }
    return remainder;
}

s64 __ll_rshift(s64 value, s64 amount) {
    return value >> amount;
}
