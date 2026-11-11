#include "common/widestring.h"

u16 *SubstituteNumberedWideStrings(const u16 *format,
                                   const u16 *first,
                                   const u16 *second,
                                   const u16 *third) {
    s32 count = 0;
    s32 previousCount;
    u16 character = *format;

    while (character != 0) {
        if (character == '%') {
            format++;
            character = *format;
            switch (character) {
            case '1':
                character = *first;
                while (character != 0) {
                    first++;
                    previousCount = count++;
                    g_awNumberedStringSubstitutionBuffer[(u16)previousCount] = character;
                    character = *first;
                }
                format++;
                break;
            case '2':
                character = *second;
                while (character != 0) {
                    second++;
                    previousCount = count++;
                    g_awNumberedStringSubstitutionBuffer[(u16)previousCount] = character;
                    character = *second;
                }
                format++;
                break;
            case '3':
                character = *third;
                while (character != 0) {
                    third++;
                    previousCount = count++;
                    g_awNumberedStringSubstitutionBuffer[(u16)previousCount] = character;
                    character = *third;
                }
                format++;
                break;
            case '%':
                previousCount = count++;
                g_awNumberedStringSubstitutionBuffer[(u16)previousCount] = '%';
                format++;
                break;
            default:
                format++;
                break;
            }
        } else {
            previousCount = count++;
            g_awNumberedStringSubstitutionBuffer[(u16)previousCount] = character;
            format++;
        }
        character = *format;
    }
    g_awNumberedStringSubstitutionBuffer[(u16)count] = 0;
    return g_awNumberedStringSubstitutionBuffer;
}
