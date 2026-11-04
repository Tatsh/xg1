#include "format.h"
#include "memory.h"

s32 FormatStringToBuffer(u8 *destination, const char *format, ...) {
    va_list arguments;
    s32 length;

    va_start(arguments, format);
    length = FormatToOutputCallback(CopyBytesAndReturnEnd, destination, format, arguments);
    va_end(arguments);
    if (length >= 0) {
        destination[length] = 0;
    }
    return length;
}
