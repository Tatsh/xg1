#ifndef XG1_WIDESTRING_H
#define XG1_WIDESTRING_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8006317c */
void FormatWideSignedInteger(u16 *destination, s32 value);

/** @ghidraAddress USA: 0x80063518 */
void FormatWideTextFromByteFormatString(u16 *destination, const char *format, ...);

/** @ghidraAddress USA: 0x80063298 */
void FormatWideHexInteger(u16 *destination, u32 value);

/** @ghidraAddress USA: 0x800965f0 */
extern const u8 g_abUppercaseHexDigits[16];

/** @ghidraAddress USA: 0x80063254 */
void FormatWideTwoDigitInteger(u16 *destination, s32 value);

/** @ghidraAddress USA: 0x80063090 */
void CopyWideString(u16 *destination, const u16 *source);

/** @ghidraAddress USA: 0x800630c0 */
void AppendWideString(u16 *destination, const u16 *source);

/** @ghidraAddress USA: 0x800630fc */
void CopyTextCodeUnitRange(u16 *destination, const u16 *source, u8 start, u8 end);

/** @ghidraAddress USA: 0x80063158 */
u16 GetWideStringLength(const u16 *string);

/** @ghidraAddress USA: 0x8005d890 */
u16 *SubstituteNumberedWideStrings(const u16 *format,
                                   const u16 *first,
                                   const u16 *second,
                                   const u16 *third);

/** @ghidraAddress USA: 0x8005da0c */
u16 *SubstituteOneWideStringArgument(const u16 *format, const u16 *first);

/** @ghidraAddress USA: 0x8005da30 */
u16 *SubstituteTwoWideStringArguments(const u16 *format, const u16 *first, const u16 *second);

/** @ghidraAddress USA: 0x8005da50 */
u16 *SubstituteThreeWideStringArguments(const u16 *format,
                                        const u16 *first,
                                        const u16 *second,
                                        const u16 *third);

#endif
