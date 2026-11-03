#include "widestring.h"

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

void CopyWideString(u16 *destination, const u16 *source) {
    if (source) {
        while (*source) {
            *destination++ = *source++;
        }
    }
    *destination = 0;
}

u16 GetWideStringLength(const u16 *string) {
    u32 length = 0;

    while (*string) {
        length++;
        string++;
    }
    return length;
}

u16 *SubstituteOneWideStringArgument(const u16 *format, const u16 *first) {
    return SubstituteNumberedWideStrings(format, first, 0, 0);
}

u16 *SubstituteTwoWideStringArguments(const u16 *format, const u16 *first, const u16 *second) {
    return SubstituteNumberedWideStrings(format, first, second, 0);
}

u16 *SubstituteThreeWideStringArguments(const u16 *format,
                                        const u16 *first,
                                        const u16 *second,
                                        const u16 *third) {
    return SubstituteNumberedWideStrings(format, first, second, third);
}
