#ifndef XG1_LIBULTRA_MEMORY_H
#define XG1_LIBULTRA_MEMORY_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8009212c */
u32 GetStringLength(const char *string);

/** @ghidraAddress USA: 0x80092154 */
char *FindByteInString(const char *string, s32 value);

/** @ghidraAddress USA: 0x80092100 */
u8 *CopyBytesForward(u8 *destination, const u8 *source, u32 count);

/** @ghidraAddress USA: 0x80092080 */
u8 *CopyBytesAndReturnEnd(u8 *destination, const u8 *source, u32 count);

#endif
