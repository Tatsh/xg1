#ifndef XG1_N64_LIBULTRA_XSTDIO_H
#define XG1_N64_LIBULTRA_XSTDIO_H

/**
 * @file
 * Internal printf conversion records, padding and digit tables, and the integer and
 * floating-point conversion routines.
 */

#include "format.h"

/** Variadic scalar representation used during a printf conversion. */
typedef union {
    s64 sll;        /*!< Signed integer value, including sign-extended 32-bit arguments. */
    u64 ull;        /*!< Unsigned view used by octal and hexadecimal conversion. */
    long double ld; /*!< Floating value; the N64 ABI uses eight bytes. */
    u16 words[4];   /*!< Big-endian halfwords; the first word includes the floating sign bit. */
} PrintfValue;

/** Complete N64 printf field state, including its output segments and padding. */
typedef struct {
    PrintfValue v; /*!< Current scalar value. */
    char *s;       /*!< Digit or string data following any prefix bytes. */
    s32 n0;        /*!< Prefix length in bytes. */
    s32 nz0;       /*!< Zero padding after the prefix. */
    s32 n1;        /*!< First data segment length. */
    s32 nz1;       /*!< Zero padding after the first data segment. */
    s32 n2;        /*!< Second data segment length, immediately after the first segment in s. */
    s32 nz2;       /*!< Zero padding after the second data segment. */
    s32 prec;      /*!< Precision; a negative value selects the conversion default. */
    s32 width;     /*!< Field width before formatting, then remaining space padding. */
    u32 nchar;     /*!< Total bytes accepted by the output callback. */
    u32 flags;     /*!< Bitwise combination of PRINTF_FLAG values. */
    char qual;     /*!< Length qualifier, zero, h, l, or L; doubled l becomes L. */
} _Pft;

/** Flags and work-buffer limits verified in the printf parser. */
enum {
    PRINTF_FLAG_NONE = 0,      /*!< Flag-table terminator associated with the null character. */
    PRINTF_FLAG_SPACE = 1,     /*!< Prefix a nonnegative signed value with a space. */
    PRINTF_FLAG_PLUS = 2,      /*!< Prefix a nonnegative signed value with a plus sign. */
    PRINTF_FLAG_LEFT = 4,      /*!< Emit field-width spaces after the conversion. */
    PRINTF_FLAG_ALTERNATE = 8, /*!< Request alternate numeric formatting. */
    PRINTF_FLAG_ZERO = 16,     /*!< Request numeric zero padding. */
    PRINTF_PADDING_CHUNK = 32, /*!< Maximum padding bytes in one callback call. */
    PRINTF_DECIMAL_BASE = 10,  /*!< Radix for parsed field widths and precisions. */
    PRINTF_DIGIT_ACCUMULATION_LIMIT = 999, /*!< Stop accumulating after this threshold. */
    PRINTF_FIELD_BUFFER_BYTES = 32, /*!< Working bytes for prefix and converted scalar data. */
    PRINTF_FLOAT_SIGN_MASK = 0x8000 /*!< Floating sign bit in the first big-endian halfword. */
};

/**
 * Verified prefix of thirty-two spaces and a terminator used for field-width padding.
 * The original allocation extent beyond this prefix is not established.
 * @ghidraAddress USA: 0x8009b818
 */
extern const char g_szPrintfSpaces[PRINTF_PADDING_CHUNK + 1];

/**
 * Verified prefix of thirty-two zero digits and a terminator used for numeric padding.
 * The original allocation extent beyond this prefix is not established.
 * @ghidraAddress USA: 0x8009b83c
 */
extern const char g_szPrintfZeros[PRINTF_PADDING_CHUNK + 1];

/** Lowercase digit alphabet for radices up to sixteen, followed by a zero terminator.
 * @ghidraAddress USA: 0x8009b868
 */
extern const char g_szPrintfDigitsLower[17];

/** Uppercase digit alphabet for radices up to sixteen, followed by a zero terminator.
 * @ghidraAddress USA: 0x8009b87c
 */
extern const char g_szPrintfDigitsUpper[17];

/**
 * Convert an integer scalar into digits and numeric padding segments.
 * Use octal for o, hexadecimal for x or X, and decimal otherwise. Only X selects uppercase
 * letters; only d and i convert a negative signed value to its unsigned magnitude. A zero
 * value with zero precision produces an empty digit segment. Store digits without a terminator
 * and consume v through unsigned division followed by signed quotient/remainder division.
 * Set n1 to the digit count. When precision exceeds n1, replace nz0 with precision minus n1.
 * Negative precision and zero padding without left alignment extend nz0 to satisfy field width.
 * Padding arithmetic wraps at 32 bits before signed comparisons. Other field members remain
 * unchanged.
 * @param field Nonnull complete state with v, s, prec, width, flags, n0, and nz0 initialised;
 * s points to at least twenty-four writable bytes, disjoint from the field and digit alphabets.
 * @param code Conversion byte, normally d, i, o, u, x, or X; other bytes select unsigned decimal.
 * @pre Source and destination of the internal digit copy do not overlap. No capacity or state
 * error is reported. The caller emits any sign or alternate-form prefix and zero padding.
 * @ghidraAddress USA: 0x80092e60
 */
void _Litob(_Pft *field, char code);

/**
 * Convert a floating scalar into digits and numeric padding segments.
 * Normal input changes the exponent bits in field->v. Zero and subnormal input produce zero;
 * infinities and NaNs produce three bytes without a terminator or field-width zero padding.
 * Negative precision selects six digits, and zero general precision selects one digit.
 * The caller emits the resulting n1/nz1/n2/nz2 segments and any nz0 prefix padding separately.
 * @param field Nonnull field with v, prec, width, flags, and n0 initialised, all other segment
 *              counts zero, and s pointing to at least PRINTF_FIELD_BUFFER_BYTES writable bytes.
 * @param code One of f, e, E, g, or G, including exponent case.
 * @ghidraAddress USA: 0x80093800
 */
void _Ldtob(_Pft *field, char code);

#endif
