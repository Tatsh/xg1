#ifndef XG1_MEMFILL_H
#define XG1_MEMFILL_H

/**
 * @file
 * Byte and word fills of memory ranges.
 */

#include "ultratypes.h"

/** Store the low byte of a value into consecutive bytes.
 * The ROM has a second entry at 0x8005dc2c with an identical loop.
 * @param destination Writable range of count bytes.
 * @param value Fill value; only its low eight bits are stored.
 * @param count Number of bytes to fill; zero returns at once.
 * @ghidraAddress USA: 0x8005dc08
 */
void FillMemoryWithByte_8005DC08(u8 *destination, u32 value, s32 count);

/** Store the low byte of a value into consecutive bytes.
 * The ROM has a second entry at 0x8005dc08 with an identical loop.
 * @param destination Writable range of count bytes.
 * @param value Fill value; only its low eight bits are stored.
 * @param count Number of bytes to fill; zero returns at once.
 * @ghidraAddress USA: 0x8005dc2c
 */
void FillMemoryWithByte_8005DC2C(u8 *destination, u32 value, s32 count);

/** Store a value into consecutive 32-bit words.
 * @param destination Writable word-aligned range of count words.
 * @param value Word to store.
 * @param count Number of words to fill; zero returns at once.
 * @ghidraAddress USA: 0x8005dc50
 */
void FillMemoryWords(u32 *destination, u32 value, s32 count);

#endif
