#ifndef XG1_RESOURCE_H
#define XG1_RESOURCE_H

#include "ultratypes.h"

typedef struct {
    u8 unknown[8]; /* +0x00 */
    u32 decodedSize;
    u8 unknownTail[4]; /* +0x0C */
} ResourceArchiveEntry;

typedef struct {
    void *data;
    u8 unknown[4]; /* +0x04: allocation size or free-list link, depending on state. */
} ResourceHandleEntry;

/** @ghidraAddress USA: 0x8015c8b8 */
extern ResourceHandleEntry *g_pMovableResourceHandleEntries;

/** @ghidraAddress USA: 0x800615dc */
void *GetResourceHandlePointer(u16 handle);

/** @ghidraAddress USA: 0x80096218 */
extern ResourceArchiveEntry *g_pResourceArchiveIndex;

/** @ghidraAddress USA: 0x80061628 */
u32 GetResourceDecodedSize(u32 index);

#endif
