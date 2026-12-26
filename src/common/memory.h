#ifndef XG1_MEMORY_H
#define XG1_MEMORY_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8005dc74 */
s32 CompareMemoryBytes(const u8 *first, const u8 *second, s32 count);

/**
 * Count must be nonnegative.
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

/** @ghidraAddress USA: 0x80094b6c */
extern void *g_pWorkHeapCursor;

/** Saved work heap base or null before the scheduler saves it.
 * @ghidraAddress USA: 0x80094b70
 */
extern void *g_pHeapResetBase;

/** @ghidraAddress USA: 0x80094b74 */
extern void *g_pSavedHeapTop;

/** @ghidraAddress USA: 0x8004d36c */
void *GetWorkHeapCursor(void);

/** @ghidraAddress USA: 0x8004d314 */
void SaveHeapCheckpoint(void);

/** @ghidraAddress USA: 0x8004d32c */
void RestoreHeapCheckpoint(void);

/** Reset the work heap cursor to its saved base or the default heap if the base is null.
 * @ghidraAddress USA: 0x8004d344
 */
void ResetWorkHeap(void);

#endif
