#include <stdarg.h>

#include "common/widestring.h"

#define XG1_WIDE_INTEGER_DEFINITION extern __inline__
#include "common/widesignedinteger.c"
#undef XG1_WIDE_INTEGER_DEFINITION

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
