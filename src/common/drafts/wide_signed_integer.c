#include "common/widestring.h"

enum { WIDE_DECIMAL_RADIX = 10 };

void FormatWideSignedInteger(u16 *destination, s32 value) {
    u32 count = 0;
    s32 negative;
    s32 digit;
    u32 index;
    u16 temporary;

    if (value < 0) {
        value = (s32)(0u - (u32)value);
        negative = 1;
    } else {
        negative = 0;
    }

    do {
        digit = value % WIDE_DECIMAL_RADIX;
        value /= WIDE_DECIMAL_RADIX;
        destination[count] = digit + '0';
        count++;
    } while (value != 0);
    if (negative) {
        destination[count++] = '-';
    }
    destination[count] = 0;
    for (index = 0; index < count / 2; index++) {
        temporary = destination[index];
        destination[index] = destination[count - index - 1];
        destination[count - index - 1] = temporary;
    }
}
