#include "io.h"

u16 __osSumcalc(const u8 *data, s32 length) {
    s32 index;
    u32 sum = 0;
    const u8 *cursor = data;

    for (index = 0; index < length; index++) {
        sum += *cursor++;
        sum &= 0xffff;
    }
    return sum;
}
