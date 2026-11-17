#include <stdarg.h>

#include "common/widestring.h"

/* Original variadic doubles occupy consecutive words without extra alignment. */
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
#define WIDE_TEXT_ARG(arguments, type)                                                             \
    ((arguments) =                                                                                 \
         (char *)(arguments) + ((sizeof(type) + sizeof(int) - 1) / sizeof(int)) * sizeof(int),     \
     *(type *)((char *)(arguments) - sizeof(type)))
#else
#define WIDE_TEXT_ARG(arguments, type) va_arg(arguments, type)
#endif

void FormatWideTextFromByteFormatString(u16 *destination, const char *format, ...) {
    char *formatData = (char *)format;
    va_list arguments;
    const u16 *wide;
    const u8 *bytes;
    u16 *cursor;
    s32 value;
    s32 negative;
    u32 count;
    u32 index;
    u16 digit;

    va_start(arguments, formatData);
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
    arguments = (char *)(&formatData + 1);
#endif
    for (; *formatData; formatData++) {
        if ((u8)*formatData == '%') {
            formatData++;
            switch ((u8)*formatData) {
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
                value = WIDE_TEXT_ARG(arguments, int);
                count = 0;
                if (value < 0) {
                    value = (s32)(0U - (u32)value);
                    negative = 1;
                } else {
                    negative = 0;
                }
                do {
                    destination[count++] = value % 10 + '0';
                    value /= 10;
                } while (value);
                if (negative) {
                    destination[count++] = '-';
                }
                destination[count] = 0;
                for (index = 0; index < count / 2; index++) {
                    digit = destination[index];
                    destination[index] = destination[count - index - 1];
                    destination[count - index - 1] = digit;
                }
                while (*destination) {
                    destination++;
                }
                break;
            case 'i':
                value = WIDE_TEXT_ARG(arguments, int);
                destination[2] = 0;
                destination[0] = value / 10 + '0';
                destination[1] = value % 10 + '0';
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
                formatData--;
                break;
            }
        } else {
            *destination++ = (u8)*formatData;
        }
    }
    *destination = 0;
    va_end(arguments);
}
