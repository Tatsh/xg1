#ifndef XG1_LIBULTRA_FORMAT_H
#define XG1_LIBULTRA_FORMAT_H

#include <stdarg.h>

#include "ultratypes.h"

typedef u8 *(*FormatOutputCallback)(u8 *destination, const u8 *source, u32 count);

/** @ghidraAddress USA: 0x80092810 */
s32 FormatToOutputCallback(FormatOutputCallback output,
                           u8 *destination,
                           const char *format,
                           va_list arguments);

/** @ghidraAddress USA: 0x800920a4 */
s32 FormatStringToBuffer(u8 *destination, const char *format, ...);

#endif
