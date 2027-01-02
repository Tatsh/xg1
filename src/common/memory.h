#ifndef XG1_MEMORY_H
#define XG1_MEMORY_H

/**
 * @file
 * Game byte comparison and overlapping copy, the main resource arena, and the work heap cursor
 * with its saved checkpoint.
 */

#include "ultratypes.h"

/**
 * Compare two byte ranges as unsigned bytes, stopping at the first difference.
 * @param first First readable range of count bytes.
 * @param second Second readable range of count bytes.
 * @param count Number of bytes to compare; zero returns zero at once.
 * @return -1 when the first differing byte of first is lower, 1 when it is higher, and zero when
 * every byte matches.
 * @ghidraAddress USA: 0x8005dc74
 */
s32 CompareMemoryBytes(const u8 *first, const u8 *second, s32 count);

/**
 * Copy bytes between ranges that may overlap.
 * Copy forwards when the source starts at or above the destination or the destination starts at
 * or beyond the end of the source. Forward copies move aligned words while at least four bytes
 * remain when both pointers are word-aligned, then copy the remaining bytes. A destination inside
 * the source range at a higher address is copied backwards one byte at a time.
 * Count must be nonnegative.
 * @param destination Writable destination range of count bytes.
 * @param source Readable source range of count bytes.
 * @param count Number of bytes to copy.
 * @ghidraAddress USA: 0x8005db1c
 */
void MoveOverlappingMemory(u8 *destination, const u8 *source, s32 count);

/** Allocate 16-byte-aligned bytes from the main resource arena.
 * The allocator advances its cursor only when the result does not cross the race depth buffer.
 * Overflow executes the N64 debug break and returns null if execution resumes.
 * @param size Requested byte count; addition and alignment use 32-bit wraparound.
 * @return Previous arena cursor, or null after an overflow break.
 * @pre The arena cursor points into writable RDRAM below the race depth buffer.
 * @ghidraAddress USA: 0x8004d37c
 */
void *AllocateMainResourceArena(u32 size);

/** Next free byte of the work heap; heap allocations return it and advance it.
 * @ghidraAddress USA: 0x80094b6c
 */
extern void *g_pWorkHeapCursor;

/** Saved work heap base or null before the scheduler saves it.
 * @ghidraAddress USA: 0x80094b70
 */
extern void *g_pHeapResetBase;

/** Work heap cursor recorded by SaveHeapCheckpoint and restored by RestoreHeapCheckpoint.
 * @ghidraAddress USA: 0x80094b74
 */
extern void *g_pSavedHeapTop;

/** Read the work heap cursor without changing it.
 * @return The current value of g_pWorkHeapCursor.
 * @ghidraAddress USA: 0x8004d36c
 */
void *GetWorkHeapCursor(void);

/** Record the work heap cursor in g_pSavedHeapTop.
 * @ghidraAddress USA: 0x8004d314
 */
void SaveHeapCheckpoint(void);

/** Return the work heap cursor to the value in g_pSavedHeapTop, releasing later allocations.
 * @ghidraAddress USA: 0x8004d32c
 */
void RestoreHeapCheckpoint(void);

/** Reset the work heap cursor to its saved base or the default heap if the base is null.
 * @ghidraAddress USA: 0x8004d344
 */
void ResetWorkHeap(void);

#endif
