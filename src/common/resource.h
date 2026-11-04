#ifndef XG1_RESOURCE_H
#define XG1_RESOURCE_H

#include "ultratypes.h"

typedef struct {
    u32 romOffset;
    u32 compressionType;
    u32 decodedSize;
    u32 compressedSize;
} ResourceArchiveEntry;

typedef union {
    u32 allocationSize;
    u16 nextFreeHandle;
} ResourceHandleState;

typedef struct {
    void *data;
    ResourceHandleState state;
} ResourceHandleEntry;

/** @ghidraAddress USA: 0x80061318 */
void *AllocatePermanentResourceBytes(u32 size);

/** @ghidraAddress USA: 0x80061398 */
void FreeMovableResourceHandle(u16 handle);

/** @ghidraAddress USA: 0x8015c8b8 */
extern ResourceHandleEntry *g_pMovableResourceHandleEntries;

/** @ghidraAddress USA: 0x800615dc */
void *GetResourceHandlePointer(u16 handle);

/** @ghidraAddress USA: 0x800615fc */
u32 GetResourceHandleAllocationSize(u16 handle);

/** @ghidraAddress USA: 0x80096218 */
extern ResourceArchiveEntry *g_pResourceArchiveIndex;

/** @ghidraAddress USA: 0x80061628 */
u32 GetResourceDecodedSize(u32 index);

#endif
