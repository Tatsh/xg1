#ifndef XG1_MEMFILL_H
#define XG1_MEMFILL_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8005dc08 */
void FillMemoryWithByte_8005DC08(u8 *destination, u32 value, s32 count);

/** @ghidraAddress USA: 0x8005dc2c */
void FillMemoryWithByte_8005DC2C(u8 *destination, u32 value, s32 count);

/** @ghidraAddress USA: 0x8005dc50 */
void FillMemoryWords(u32 *destination, u32 value, s32 count);

#endif
