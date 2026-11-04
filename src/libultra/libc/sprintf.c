#include "format.h"
#include "memory.h"

s32 sprintf(char *destination, const char *format, ...) {
    va_list arguments;
    s32 length;

    va_start(arguments, format);
    length = FormatToOutputCallback(CopyBytesAndReturnEnd, (u8 *)destination, format, arguments);
    va_end(arguments);
    if (length >= 0) {
        destination[length] = 0;
    }
    return length;
}
