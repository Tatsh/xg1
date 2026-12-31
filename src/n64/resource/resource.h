#ifndef XG1_RESOURCE_H
#define XG1_RESOURCE_H

#include "os.h"

/** One indexed resource in the permanent ROM archive. */
typedef struct {
    u32 romOffset;       /*!< Byte offset from the archive ROM base. */
    u32 compressionType; /*!< Four-character COPY, LHUF, or LZSS tag. */
    u32 decodedSize;     /*!< Number of output bytes used to allocate storage. */
    u32 compressedSize;  /*!< Compressed byte count supplied to the LZSS decoder. */
} ResourceArchiveEntry;

/** Compression tags stored as big-endian four-character words in the archive index. */
enum {
    RESOURCE_COMPRESSION_COPY = 0x434F5059, /*!< Uncompressed ROM copy. */
    RESOURCE_COMPRESSION_LHUF = 0x4C485546, /*!< Adaptive Huffman/LZ stream. */
    RESOURCE_COMPRESSION_LZSS = 0x4C5A5353  /*!< LZSS stream. */
};

/** @ghidraAddress USA: 0x8004b650 */
extern u32 g_dwPermanentResourceArchiveRomOffset;

enum {
    RESOURCE_HANDLE_COUNT = 256U,
    RESOURCE_FIRST_HANDLE = 1,
    RESOURCE_ARENA_SIZE = 0x100000U,
    RESOURCE_ARCHIVE_INDEX_OFFSET = 8
};

/** @ghidraAddress USA: 0x8015c8c8 */
extern u32 g_dwResourceArchiveEntryCount;

/** @ghidraAddress USA: 0x80061128 */
void InitializeMovableResourceHeap(void);

/** Allocate a movable handle from the free list and reserve aligned storage.
 * @param size Requested byte count, rounded to 16 bytes with an eight-byte minimum.
 * @return Allocated handle, or zero if no free handle or block is available.
 * @pre The movable resource heap is initialised.
 * @ghidraAddress USA: 0x80061220
 */
u16 AllocateMovableResourceHandle(u32 size);

/**
 * Allocate a movable handle and load one indexed ROM resource into it.
 * COPY, LZSS, and LHUF entries invoke their respective ROM readers. Unsupported tags free the
 * newly allocated handle. Decoder return values are ignored.
 * @param index Resource index in the current archive.
 * @return New movable handle, or zero for an invalid index, allocation failure, or unsupported tag.
 * @pre The archive index, movable heap, and ROM streaming services are initialised.
 * @ghidraAddress USA: 0x8006171c
 */
u16 LoadResourceWithMovableHandle(u32 index);

/** @ghidraAddress USA: 0x80061644 */
s32 DecodeResourceIntoBuffer(u32 index, void *destination);

typedef union {
    u32 allocationSize;
    u16 nextFreeHandle;
} ResourceHandleState;

typedef struct {
    void *data;
    ResourceHandleState state;
} ResourceHandleEntry;

typedef struct ResourceHeapFreeBlock {
    /* The free extent includes this header. */
    u32 size;
    struct ResourceHeapFreeBlock *next;
} ResourceHeapFreeBlock;

/** @ghidraAddress USA: 0x8015c8c0 */
extern ResourceHeapFreeBlock g_adMovableResourceFreeListSentinel;

/** Move live allocations into the earliest free extent and merge adjacent free blocks.
 * Each moved allocation keeps its handle; the free-list head is advanced past its new location.
 * @pre The free list describes a valid arena and each live allocation immediately following a
 * free extent belongs to a handle table entry. Otherwise the original search may not terminate.
 * @ghidraAddress USA: 0x80061470
 */
void CompactMovableResourceHeap(void);

/** @ghidraAddress USA: 0x80061580 */
void GetResourceHeapFreeSpaceStatistics(u32 *total, u32 *largest, u32 *count);

/** @ghidraAddress USA: 0x80157a10 */
extern s32 g_nPendingResourceStreamDmaTransfers;

/** @ghidraAddress USA: 0x801676c8 */
extern OSMesgQueue g_adPiDmaCompletionQueue;

/** @ghidraAddress USA: 0x80056d1c */
void DrainResourceStreamTransfers(void);

/** @ghidraAddress USA: 0x80061318 */
void *AllocatePermanentResourceBytes(u32 size);

/**
 * Allocate permanent storage and decode one indexed archive resource into it.
 * Decoded size rounds up to sixteen bytes. Invalid indices and insufficient free storage return
 * null. Supported archive entries select copy, LZSS, or LZHUF decoding; decoder results are unused.
 * Unsupported compression tags return allocated storage without filling its contents.
 * @param index Unsigned resource index in the current archive table.
 * @return Allocated resource storage, or null before decoding if validation or allocation fails.
 * @pre Archive metadata, permanent heap, and ROM streaming services are initialised. Resource
 * sizes permit sixteen-byte rounding and destination storage remains valid until heap reset.
 * @ghidraAddress USA: 0x80061860
 */
void *LoadResourceIntoPermanentStorage(u32 index);

/** @ghidraAddress USA: 0x80061398 */
void FreeMovableResourceHandle(u16 handle);

/** @ghidraAddress USA: 0x8015c8b8 */
extern ResourceHandleEntry *g_pMovableResourceHandleEntries;

/** @ghidraAddress USA: 0x8015c8bc */
extern u16 g_wMovableResourceFreeHandleHead;

/** @ghidraAddress USA: 0x800615dc */
void *GetResourceHandlePointer(u16 handle);

/** @ghidraAddress USA: 0x800615fc */
u32 GetResourceHandleAllocationSize(u16 handle);

/** @ghidraAddress USA: 0x80096218 */
extern ResourceArchiveEntry *g_pResourceArchiveIndex;

/** @ghidraAddress USA: 0x80061628 */
u32 GetResourceDecodedSize(u32 index);

#endif
