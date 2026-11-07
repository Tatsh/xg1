#ifndef XG1_LIBULTRA_MEMORY_H
#define XG1_LIBULTRA_MEMORY_H

#include <stddef.h>

#include "ultratypes.h"

/** @ghidraAddress USA: 0x80091d20 */
void bzero(void *memory, s32 size);

/** @ghidraAddress USA: 0x8009212c */
size_t strlen(const char *string);

/** @ghidraAddress USA: 0x80092154 */
char *strchr(const char *string, s32 value);

/** @ghidraAddress USA: 0x80092100 */
void *memcpy(void *destination, const void *source, size_t count);

/** @ghidraAddress USA: 0x80092080 */
u8 *CopyBytesAndReturnEnd(u8 *destination, const u8 *source, u32 count);

#endif
