#ifndef XG1_N64_LIBULTRA_INCLUDE_XLDTOB_H
#define XG1_N64_LIBULTRA_INCLUDE_XLDTOB_H

/**
 * @file
 * Constants and read-only tables of the printf floating-point conversion.
 */

#include "n64/libultra/include/xstdio.h"

/** Floating conversion limits and IEEE double fields verified in the ROM formatter. */
enum {
    PRINTF_FLOAT_DEFAULT_PRECISION = 6,     /*!< Default digits after the decimal point. */
    PRINTF_FLOAT_GENERAL_MIN_EXPONENT = -4, /*!< Lowest exponent using fixed general format. */
    PRINTF_FLOAT_MAX_DIGITS = 19,  /*!< Maximum requested significant digits before chunking. */
    PRINTF_FLOAT_CHUNK_DIGITS = 8, /*!< Decimal digits generated from each integer chunk. */
    PRINTF_FLOAT_POWER_COUNT = 9,  /*!< Powers for binary decomposition of decimal scaling. */
    PRINTF_FLOAT_LOG_NUMERATOR = 30103,      /*!< Numerator approximating log10(2). */
    PRINTF_FLOAT_LOG_DENOMINATOR = 100000,   /*!< Denominator approximating log10(2). */
    PRINTF_FLOAT_ESTIMATE_BIAS = 4,          /*!< Decimal exponent bias before scaling alignment. */
    PRINTF_FLOAT_SCALE_GROUP = 4,            /*!< Decimal exponent alignment during scaling. */
    PRINTF_FLOAT_FIXED_EXTRA_DIGITS = 10,    /*!< Fixed-format digit allowance before rounding. */
    PRINTF_FLOAT_EXPONENT_MASK = 0x7ff0,     /*!< Exponent bits in the first big-endian halfword. */
    PRINTF_FLOAT_EXPONENT_SHIFT = 4,         /*!< Shift of exponent bits in the first halfword. */
    PRINTF_FLOAT_EXPONENT_SPECIAL = 0x7ff,   /*!< All-ones exponent for NaN and infinity. */
    PRINTF_FLOAT_MANTISSA_HEAD = 0xf,        /*!< Mantissa bits in the first big-endian halfword. */
    PRINTF_FLOAT_SIGN_AND_MANTISSA = 0x800f, /*!< Bits preserved during exponent normalisation. */
    PRINTF_FLOAT_UNIT_EXPONENT = 0x3ff0,     /*!< Encoded exponent for a value in [1, 2). */
    PRINTF_FLOAT_EXPONENT_BIAS = 0x3fe,   /*!< Bias subtracted for the decimal exponent estimate. */
    PRINTF_FLOAT_FINITE = -1,             /*!< Finite nonzero normal input. */
    PRINTF_FLOAT_ZERO = 0,                /*!< Zero or subnormal input in this implementation. */
    PRINTF_FLOAT_INFINITY = 1,            /*!< Infinite input. */
    PRINTF_FLOAT_NAN = 2,                 /*!< Not-a-number input. */
    PRINTF_FLOAT_SPECIAL_BYTES = 3,       /*!< Bytes emitted for NaN or infinity. */
    PRINTF_FLOAT_EXPONENT_HUNDREDS = 100, /*!< Divisor for the exponent hundreds digit. */
    PRINTF_FLOAT_EXPONENT_THOUSANDS = 1000 /*!< Divisor for the exponent thousands digit. */
};

/**
 * Powers 10^(2^index), from ten through 10^256.
 * @ghidraAddress USA: 0x8004d0c8
 */
extern const f64 g_adPrintfDecimalPowers[PRINTF_FLOAT_POWER_COUNT];
/** NaN text with its terminator. @ghidraAddress USA: 0x8004d110 */
extern const char g_szPrintfNaN[PRINTF_FLOAT_SPECIAL_BYTES + 1];
/** Infinity text with its terminator. @ghidraAddress USA: 0x8004d114 */
extern const char g_szPrintfInfinity[PRINTF_FLOAT_SPECIAL_BYTES + 1];
/** Zero digit with its terminator. @ghidraAddress USA: 0x8004d118 */
extern const char g_szPrintfFloatingZero[2];
/** Decimal multiplier for the next eight-digit chunk. @ghidraAddress USA: 0x8004d120 */
extern const f64 g_dPrintfChunkBase;

#endif
