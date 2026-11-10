#include "common/widestring.h"

enum { WIDE_DECIMAL_RADIX = 10, WIDE_DECIMAL_FRACTION_SCALE = 100 };

void FormatWideDecimalTwoPlaces(u16 *destination, f64 value) {
    s32 scaled = (s32)(value * WIDE_DECIMAL_FRACTION_SCALE + 0.5);
    s32 integer = scaled / WIDE_DECIMAL_FRACTION_SCALE;
    s32 negative;
    s32 remainder;
    u32 count = 0;
    u32 index;
    u16 digit;
    u16 *cursor;

    if (integer < 0) {
        integer = -integer;
        negative = 1;
    } else {
        negative = 0;
    }
    do {
        remainder = integer % WIDE_DECIMAL_RADIX;
        integer /= WIDE_DECIMAL_RADIX;
        destination[count++] = remainder + '0';
    } while (integer);
    if (negative) {
        destination[count++] = '-';
    }
    destination[count] = 0;
    for (index = 0; index < count / 2; index++) {
        digit = destination[index];
        destination[index] = destination[count - index - 1];
        destination[count - index - 1] = digit;
    }
    if (scaled < 0) {
        scaled = (s32)(0u - (u32)scaled);
    }
    count = 0;
    cursor = destination;
    while (*cursor) {
        cursor++;
        count++;
    }
    destination += (u16)count;
    *destination++ = '.';
    *destination++ = scaled % WIDE_DECIMAL_FRACTION_SCALE / WIDE_DECIMAL_RADIX + '0';
    *destination++ = scaled % WIDE_DECIMAL_RADIX + '0';
    *destination = 0;
}
