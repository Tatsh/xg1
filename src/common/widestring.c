#include "widestring.h"

void CopyWideString(u16 *destination, const u16 *source) {
    if (source) {
        while (*source) {
            *destination++ = *source++;
        }
    }
    *destination = 0;
}

void AppendWideString(u16 *destination, const u16 *source) {
    while (*destination++) {
    }
    destination--;
    if (source) {
        while (*source) {
            *destination++ = *source++;
        }
    }
    *destination = 0;
}

void CopyTextCodeUnitRange(u16 *destination, const u16 *source, u8 start, u8 end) {
    s32 index = 0;

    while (index < end - start) {
        destination[index] = source[index + start];
        index++;
    }
    destination[index] = 0;
}

u16 GetWideStringLength(const u16 *string) {
    u32 length = 0;

    while (*string) {
        length++;
        string++;
    }
    return length;
}
