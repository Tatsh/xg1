#include "common/stringutil.h"

#ifndef XG1_STRING_COMPARE_DEFINITION
#define XG1_STRING_COMPARE_DEFINITION
#endif

XG1_STRING_COMPARE_DEFINITION s32 CompareAsciiStringsIgnoringCase(const u8 *first,
                                                                  const u8 *second) {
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
