#include <stdarg.h>

#include "common/widestring.h"

/* SN64 reorders reads through a const pointer across updates to the format cursor. */
#define FORMAT_BYTE(pointer) (*(u8 *)(pointer))

/* Original variadic doubles occupy consecutive words without extra alignment. */
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
#define WIDE_TEXT_ARG(arguments, type)                                                             \
    ((arguments) =                                                                                 \
         (char *)(arguments) + ((sizeof(type) + sizeof(int) - 1) / sizeof(int)) * sizeof(int),     \
     *(type *)((char *)(arguments) - sizeof(type)))
#else
#define WIDE_TEXT_ARG(arguments, type) va_arg(arguments, type)
#endif

enum { WIDE_DECIMAL_RADIX = 10 };

void FormatWideSignedInteger(u16 *destination, s32 value) {
    u32 count = 0;
    s32 negative;
    s32 digit;
    u32 index;

    if (value < 0) {
        value = (s32)(0u - (u32)value);
        negative = 1;
    } else {
        negative = 0;
    }

    do {
        digit = value % WIDE_DECIMAL_RADIX;
        value /= WIDE_DECIMAL_RADIX;
        destination[count++] = digit + '0';
    } while (value != 0);
    if (negative) {
        destination[count++] = '-';
    }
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

void FormatWideTextFromByteFormatString(u16 *destination, const char *format, ...) {
    va_list arguments;
    const u16 *wide;
    const u8 *bytes;
    u16 *cursor;

    va_start(arguments, format);
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
    arguments = (char *)(&format + 1);
#endif
    for (; FORMAT_BYTE(format); format++) {
        if (FORMAT_BYTE(format) == '%') {
            format++;
            switch (FORMAT_BYTE(format)) {
            case 's':
                wide = WIDE_TEXT_ARG(arguments, const u16 *);
                cursor = destination;
                if (wide) {
                    while (*wide) {
                        *cursor++ = *wide++;
                    }
                }
                *cursor = 0;
                while (*destination) {
                    destination++;
                }
                break;
            case 'a':
                bytes = WIDE_TEXT_ARG(arguments, const u8 *);
                while (*bytes) {
                    *destination++ = *bytes++;
                }
                break;
            case 'd':
                FormatWideSignedInteger(destination, WIDE_TEXT_ARG(arguments, int));
                while (*destination) {
                    destination++;
                }
                break;
            case 'i':
                FormatWideTwoDigitInteger(destination, WIDE_TEXT_ARG(arguments, int));
                while (*destination) {
                    destination++;
                }
                break;
            case 'f':
                FormatWideDecimalTwoPlaces(destination, WIDE_TEXT_ARG(arguments, f64));
                while (*destination) {
                    destination++;
                }
                break;
            case '%':
                *destination++ = '%';
                break;
            case 0:
                format--;
                break;
            }
        } else {
            *destination++ = FORMAT_BYTE(format);
        }
    }
    *destination = 0;
    va_end(arguments);
}
