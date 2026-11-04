#ifndef XG1_STRINGUTIL_H
#define XG1_STRINGUTIL_H

#include "ultratypes.h"

/**
 * @return Zero for equality after ASCII case folding, or -1 for any difference.
 * @ghidraAddress USA: 0x800db2c4
 */
s32 CompareAsciiStringsIgnoringCase(const u8 *first, const u8 *second);

/** @ghidraAddress USA: 0x80075d94 */
u32 GetStringSizeIncludingTerminator(const u8 *string);

#endif
