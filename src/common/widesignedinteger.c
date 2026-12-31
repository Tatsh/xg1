#include "common/widestring.h"

#ifndef XG1_WIDE_INTEGER_DEFINITION
#define XG1_WIDE_INTEGER_DEFINITION
#endif

enum { WIDE_DECIMAL_RADIX = 10 };

XG1_WIDE_INTEGER_DEFINITION void FormatWideSignedInteger(u16 *destination, s32 value) {
    u32 count = 0;
    s32 negative;
    s32 digit;
    u32 index;

    if (value < 0) {
        value = (s32)(0u - (u32)value);
        negative = 1;
    } else {
        negative = 0;
    }

    do {
        digit = value % WIDE_DECIMAL_RADIX;
        value /= WIDE_DECIMAL_RADIX;
        destination[count++] = digit + '0';
    } while (value != 0);
    if (negative) {
        destination[count++] = '-';
    }
    destination[count] = 0;
    for (index = 0; index < count / 2; index++) {
        digit = destination[index];
        destination[index] = destination[count - index - 1];
        destination[count - index - 1] = digit;
    }
}

XG1_WIDE_INTEGER_DEFINITION void FormatWideTwoDigitInteger(u16 *destination, s32 value) {
    destination[2] = 0;
    destination[0] = value / 10 + '0';
    destination[1] = value % 10 + '0';
}
