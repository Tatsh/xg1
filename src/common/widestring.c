#include "widestring.h"

u16 *SubstituteTwoWideStringArguments(const u16 *format, const u16 *first, const u16 *second) {
    return SubstituteNumberedWideStrings(format, first, second, 0);
}

u16 *SubstituteThreeWideStringArguments(const u16 *format,
                                        const u16 *first,
                                        const u16 *second,
                                        const u16 *third) {
    return SubstituteNumberedWideStrings(format, first, second, third);
}
