#include "widestring.h"

void FormatWideHexInteger(u16 *destination, u32 value) {
    u32 count = 0;
    u32 index;
    u16 digit;

    *destination++ = '$';
    do {
        destination[count++] = g_abUppercaseHexDigits[value & 15];
        value >>= 4;
    } while (value);
    destination[count] = 0;
    for (index = 0; index < count / 2; index++) {
        digit = destination[index];
        destination[index] = destination[count - index - 1];
        destination[count - index - 1] = digit;
    }
}

void FormatWideTwoDigitInteger(u16 *destination, s32 value) {
    destination[2] = 0;
    destination[0] = value / 10 + '0';
    destination[1] = value % 10 + '0';
}
