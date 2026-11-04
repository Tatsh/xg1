#include "stringutil.h"

s32 CompareAsciiStringsIgnoringCase(const u8 *first, const u8 *second) {
    u32 firstByte;
    u32 secondByte;

    while (*first || *second) {
        firstByte = *first;
        secondByte = *second;
        if (firstByte >= 'A' && firstByte <= 'Z') {
            firstByte += 'a' - 'A';
        }
        if (secondByte >= 'A' && secondByte <= 'Z') {
            secondByte += 'a' - 'A';
        }
        if (firstByte != secondByte) {
            return -1;
        }
        first++;
        second++;
    }
    return 0;
}

u32 GetStringSizeIncludingTerminator(const u8 *string) {
    const u8 *end = string;

    while (*end++) {
    }
    return end - string;
}
