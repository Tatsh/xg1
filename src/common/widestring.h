#ifndef XG1_WIDESTRING_H
#define XG1_WIDESTRING_H

/**
 * @file
 * Sixteen-bit text strings (number formatting, copying, appending, length, and numbered
 * substitution).
 */

#include "ultratypes.h"

/** Number of output code units between this buffer and the next BSS symbol. */
#define NUMBERED_STRING_SUBSTITUTION_CAPACITY 256

/** Shared 16-bit substitution result, overwritten by the next substitution.
 * @ghidraAddress USA: 0x8015c048
 */
extern u16 g_awNumberedStringSubstitutionBuffer[NUMBERED_STRING_SUBSTITUTION_CAPACITY];

/**
 * Format a signed integer as zero-terminated decimal 16-bit text.
 *
 * @param[out] destination Writable buffer with at least 12 code units.
 * @param[in] value Signed integer to format; original 32-bit negation applies to the minimum value.
 * @ghidraAddress USA: 0x8006317c
 */
void FormatWideSignedInteger(u16 *destination, s32 value);

/**
 * Format a decimal value with two fractional digits as zero-terminated 16-bit text.
 *
 * Truncate value times 100 plus 0.5 to a signed integer. The sign comes from the scaled
 * integer divided by 100; a negative result with zero integer part does not produce a minus.
 * Fractional digits use the scaled integer's wrapping absolute value. The minimum signed
 * integer therefore produces nondecimal fractional code units. Rounding is asymmetric for
 * negative values. Output always has an integer digit, a point, two fraction units, and zero.
 * @param[out] destination Writable buffer with at least 13 code units, including the terminator.
 * @param[in] value Finite value whose scaled conversion fits a signed 32-bit integer.
 * @ghidraAddress USA: 0x80063330
 */
void FormatWideDecimalTwoPlaces(u16 *destination, f64 value);

/**
 * Format a byte format string into zero-terminated 16-bit text.
 *
 * Recognised conversions are `%%s` (16-bit text), `%%a` (byte text), `%%d` (signed decimal),
 * `%%i` (two digit arithmetic), `%%f` (double with two fractional digits), and `%%%%`.
 * Unsupported escapes are discarded without consuming arguments; a trailing percent is
 * discarded. Ordinary bytes, including values above 127, widen without sign extension.
 * A null `%%s` argument inserts empty text; `%%a` requires a nonnull byte string. The `%%i`
 * conversion applies signed division and remainder without clamping to zero through 99.
 * Signed decimal retains the original wrapping negation for the minimum 32-bit value,
 * which produces nondecimal code units for that input. Output is unbounded.
 *
 * @param[out] destination Writable buffer with sufficient space for all output and its terminator.
 * @param[in] format Zero-terminated byte format with percent escapes.
 * @param ... Promoted arguments required by the format conversions.
 * @pre Input strings are terminated and do not overlap writable output. Destination has
 * room for intermediate conversion terminators as well as the final result. Each `%%f`
 * value satisfies FormatWideDecimalTwoPlaces's finite, representable-conversion bounds.
 * Original N64 variadic doubles occupy consecutive words without additional alignment.
 * @ghidraAddress USA: 0x80063518
 */
void FormatWideTextFromByteFormatString(u16 *destination, const char *format, ...);

/**
 * Format an unsigned integer as uppercase hexadecimal with a dollar prefix.
 *
 * @param[out] destination Writable buffer with at least ten code units, including the terminator.
 * @param[in] value Unsigned integer to format without leading zeroes.
 * @ghidraAddress USA: 0x80063298
 */
void FormatWideHexInteger(u16 *destination, u32 value);

/**
 * ASCII digits zero through nine followed by uppercase A through F, without a terminator.
 * @ghidraAddress USA: 0x800965f0
 */
extern const u8 g_abUppercaseHexDigits[16];

/**
 * Write two decimal code units and a zero terminator.
 *
 * @param[out] destination Writable buffer with at least three code units.
 * @param[in] value Integer normally in 0..99; division and remainder are applied without clamping.
 * @ghidraAddress USA: 0x80063254
 */
void FormatWideTwoDigitInteger(u16 *destination, s32 value);

/**
 * Copy a zero-terminated 16-bit string.
 *
 * @param[out] destination Writable output with space for the string and its terminator.
 * @param[in] source Input string, or null to produce an empty string.
 * @ghidraAddress USA: 0x80063090
 */
void CopyWideString(u16 *destination, const u16 *source);

/**
 * Append a zero-terminated 16-bit string to an existing string.
 *
 * @param[in,out] destination Zero-terminated writable string with space for appended text and
 * terminator.
 * @param[in] source Input string, or null to retain destination text.
 * @ghidraAddress USA: 0x800630c0
 */
void AppendWideString(u16 *destination, const u16 *source);

/**
 * Copy a half-open range of code units and append a zero terminator.
 *
 * @param[out] destination Writable output with space for the range and terminator.
 * @param[in] source Readable input including every selected code unit.
 * @param[in] start Inclusive starting code-unit index.
 * @param[in] end Exclusive ending code-unit index; end at or below start produces empty text.
 * @ghidraAddress USA: 0x800630fc
 */
void CopyTextCodeUnitRange(u16 *destination, const u16 *source, u8 start, u8 end);

/**
 * Count code units before a 16-bit string terminator.
 *
 * @param[in] string Nonnull zero-terminated input string.
 * @return Code-unit count truncated to 16 bits.
 * @ghidraAddress USA: 0x80063158
 */
u16 GetWideStringLength(const u16 *string);

/**
 * Substitute percent-numbered arguments into shared 16-bit scratch storage.
 *
 * Each argument pointer advances as its text is copied. Repeated references insert only
 * remaining argument text. A doubled percent produces a literal percent; other escapes
 * are discarded. Output is unbounded and uses a 16-bit code-unit index.
 *
 * @param[in] format Zero-terminated format with percent-one, percent-two, and percent-three
 * escapes.
 * @param[in] first Argument for percent-one; must be nonnull when referenced.
 * @param[in] second Argument for percent-two; must be nonnull when referenced.
 * @param[in] third Argument for percent-three; must be nonnull when referenced.
 * @return Shared zero-terminated scratch result, overwritten by the next substitution.
 * @ghidraAddress USA: 0x8005d890
 */
u16 *SubstituteNumberedWideStrings(const u16 *format,
                                   const u16 *first,
                                   const u16 *second,
                                   const u16 *third);

/**
 * Substitute one numbered argument through SubstituteNumberedWideStrings.
 *
 * @param[in] format Zero-terminated format; only the first argument may be referenced.
 * @param[in] first Zero-terminated text for percent-one escapes.
 * @return Shared scratch result with the lifetime and consumption rules of
 * SubstituteNumberedWideStrings.
 * @ghidraAddress USA: 0x8005da0c
 */
u16 *SubstituteOneWideStringArgument(const u16 *format, const u16 *first);

/**
 * Substitute two numbered arguments through SubstituteNumberedWideStrings.
 *
 * @param[in] format Zero-terminated format; only the first two arguments may be referenced.
 * @param[in] first Zero-terminated text for percent-one escapes.
 * @param[in] second Zero-terminated text for percent-two escapes.
 * @return Shared scratch result with the lifetime and consumption rules of
 * SubstituteNumberedWideStrings.
 * @ghidraAddress USA: 0x8005da30
 */
u16 *SubstituteTwoWideStringArguments(const u16 *format, const u16 *first, const u16 *second);

/**
 * Substitute three numbered arguments through SubstituteNumberedWideStrings.
 *
 * @param[in] format Zero-terminated format with up to three numbered arguments.
 * @param[in] first Zero-terminated text for percent-one escapes.
 * @param[in] second Zero-terminated text for percent-two escapes.
 * @param[in] third Zero-terminated text for percent-three escapes.
 * @return Shared scratch result with the lifetime and consumption rules of
 * SubstituteNumberedWideStrings.
 * @ghidraAddress USA: 0x8005da50
 */
u16 *SubstituteThreeWideStringArguments(const u16 *format,
                                        const u16 *first,
                                        const u16 *second,
                                        const u16 *third);

#endif
