#include "widestring.h"

void FormatWideTwoDigitInteger(u16 *destination, s32 value) {
    destination[2] = 0;
    destination[0] = value / 10 + '0';
    destination[1] = value % 10 + '0';
}
