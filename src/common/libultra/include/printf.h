#ifndef XG1_LIBULTRA_PRINTF_H
#define XG1_LIBULTRA_PRINTF_H

/**
 * @file
 * SDK formatted output into a byte buffer.
 */

#include "ultratypes.h"

/** Format variadic arguments into a buffer through _Printf and terminate the result.
 * The terminator is written only when the length is nonnegative.
 * @param destination Writable buffer large enough for the output and its terminator.
 * @param format Terminated format string.
 * @return Number of bytes written before the terminator.
 * @ghidraAddress USA: 0x800920a4
 */
s32 sprintf(char *destination, const char *format, ...);

#endif
