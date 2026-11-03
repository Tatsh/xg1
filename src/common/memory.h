#ifndef XG1_MEMORY_H
#define XG1_MEMORY_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8004d37c */
void *AllocateMainResourceArena(u32 size);

/** @ghidraAddress USA: 0x80094b6c */
extern void *g_pWorkHeapCursor;

/** @ghidraAddress USA: 0x80094b74 */
extern void *g_pSavedHeapTop;

/** @ghidraAddress USA: 0x8004d36c */
void *GetWorkHeapCursor(void);

/** @ghidraAddress USA: 0x8004d314 */
void SaveHeapCheckpoint(void);

/** @ghidraAddress USA: 0x8004d32c */
void RestoreHeapCheckpoint(void);

#endif
