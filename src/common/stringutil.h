#ifndef XG1_STRINGUTIL_H
#define XG1_STRINGUTIL_H

/**
 * @file
 * Case-insensitive comparison and size of terminated byte strings.
 */

#include "ultratypes.h"

/**
 * Compare two terminated byte strings after folding ASCII capital letters to lowercase.
 * Comparison continues while either string has a nonzero byte.
 * @param first First readable terminated string.
 * @param second Second readable terminated string.
 * @return Zero for equality after ASCII case folding, or -1 for any difference.
 * @ghidraAddress USA: 0x800db2c4
 */
s32 CompareAsciiStringsIgnoringCase(const u8 *first, const u8 *second);

/** Count the bytes of a terminated string including its terminator.
 * @param string Readable terminated string.
 * @return Number of bytes before the terminator plus one.
 * @ghidraAddress USA: 0x80075d94
 */
u32 GetStringSizeIncludingTerminator(const u8 *string);

#endif
