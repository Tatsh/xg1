#ifndef XG1_LIBULTRA_MEMORY_H
#define XG1_LIBULTRA_MEMORY_H

/**
 * @file
 * SDK memory and string routines (byte copies, clearing, and string length and search).
 */

#include <stddef.h>

#include "ultratypes.h"

/** Copy bytes with overlap handling and return the original destination.
 * Copy backwards when the destination starts inside the source range at a higher address;
 * otherwise copy forwards. Equal pointers or zero count return without accessing memory.
 * Matching four-byte alignments and at least sixteen bytes enable aligned word blocks;
 * other transfers use signed-byte loads whose stored low bytes preserve the data.
 * @param source Readable source range of count bytes.
 * @param destination Writable destination range of count bytes; overlap is supported.
 * @param count Nonnegative byte count.
 * @return The original destination pointer, including for an empty or identical range.
 * @pre Ranges use the SDK's flat address model, have representable endpoints, and support
 * aligned sixteen-bit and thirty-two-bit accesses. Negative counts are outside the contract.
 * @ghidraAddress USA: 0x80091a10
 */
void *bcopy(const void *source, void *destination, s32 count);

/** Fill a contiguous byte range with zero.
 * @param memory Writable range of size bytes.
 * @param size Nonnegative byte count.
 * @ghidraAddress USA: 0x80091d20
 */
void bzero(void *memory, s32 size);

/** Count bytes before a string's zero terminator.
 * @param string Nonnull zero-terminated byte string.
 * @return Number of bytes preceding the terminator.
 * @ghidraAddress USA: 0x8009212c
 */
size_t strlen(const char *string);

/** Find the first occurrence of a byte in a terminated string.
 * @param string Nonnull zero-terminated byte string.
 * @param value Character value narrowed to its low eight bits; zero finds the terminator.
 * @return Pointer to the matching byte, or null when no match precedes the terminator.
 * @ghidraAddress USA: 0x80092154
 */
char *strchr(const char *string, s32 value);

/** Copy bytes forwards and return the original destination.
 * @param destination Writable range of count bytes.
 * @param source Readable range of count bytes.
 * @param count Number of bytes to copy; zero performs no memory accesses.
 * @return The original destination pointer.
 * @pre Source and destination ranges do not overlap.
 * @ghidraAddress USA: 0x80092100
 */
void *memcpy(void *destination, const void *source, size_t count);

/** Copy bytes and return the end of the destination range.
 * @param destination Writable range of count bytes.
 * @param source Readable range of count bytes.
 * @param count Number of bytes to copy.
 * @return Destination plus count, immediately after the copied bytes.
 * @pre Source and destination ranges do not overlap and have representable endpoints.
 * @ghidraAddress USA: 0x80092080
 */
u8 *CopyBytesAndReturnEnd(u8 *destination, const u8 *source, u32 count);

#endif
