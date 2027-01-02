#ifndef XG1_LIBULTRA_FORMAT_H
#define XG1_LIBULTRA_FORMAT_H

/**
 * @file
 * SDK formatted-output engine and the callback type that receives its output.
 */

#include <stdarg.h>

#include "printf.h"
#include "ultratypes.h"

/**
 * Append output bytes and return the next destination, or null to stop formatting.
 * @param destination Current output context or byte cursor.
 * @param source Nonnull bytes to append; termination is not required.
 * @param count Number of source bytes.
 * @return Updated output context, or null when output fails.
 */
typedef u8 *(*FormatOutputCallback)(u8 *destination, const u8 *source, u32 count);

/**
 * Format a variadic argument list through an output callback.
 * Output failure stops formatting and returns the number of bytes already accepted.
 * The destination is an opaque callback context and may be null if the callback permits it.
 * The current implementation requires the Nintendo 64 argument-list ABI.
 * @param output Nonnull output callback.
 * @param destination Initial callback context.
 * @param format Nonnull terminated format string.
 * @param arguments Argument list corresponding to the format conversions.
 * @return Number of accepted output bytes, converted to a signed 32-bit result.
 * @ghidraAddress USA: 0x80092810
 */
s32 _Printf(FormatOutputCallback output, u8 *destination, const char *format, va_list arguments);

#endif
