#ifndef XG1_RESOURCE_H
#define XG1_RESOURCE_H

/**
 * @file
 * Index of the permanent resource archive, the movable handle heap, and the allocator of
 * permanent resource storage.
 */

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

/** ROM offset of the permanent resource archive. Its first word is the entry count.
 * @ghidraAddress USA: 0x8004b650 */
extern u32 g_dwPermanentResourceArchiveRomOffset;

/** Sizes of the movable handle table, its arena, and the archive header. */
enum {
    RESOURCE_HANDLE_COUNT = 256U, /*!< Handle table entries; handle zero is never allocated. */
    RESOURCE_FIRST_HANDLE = 1,    /*!< First handle on the free list after initialisation. */
    /** Bytes of the arena shared by movable and permanent data. */
    RESOURCE_ARENA_SIZE = 0x100000U,
    RESOURCE_ARCHIVE_INDEX_OFFSET = 8 /*!< Offset of the first index entry in the archive. */
};

/** Number of entries in the archive index, read from the first word of the archive.
 * @ghidraAddress USA: 0x8015c8c8 */
extern u32 g_dwResourceArchiveEntryCount;

/** Allocate the handle table and the 1 MiB arena, then load the archive index.
 * Every handle is linked into the free list from handle one, and the arena forms one free block.
 * The index is read into permanent storage from the end of that block.
 * @ghidraAddress USA: 0x80061128 */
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

/** Decode one indexed archive resource into caller storage.
 * @param index Resource index in the current archive, not range checked.
 * @param destination Storage for the decoded size of the entry.
 * @return One for a COPY, LZSS, or LHUF entry, or zero for an unsupported tag.
 * @ghidraAddress USA: 0x80061644 */
s32 DecodeResourceIntoBuffer(u32 index, void *destination);

/** Size of a live allocation, or the link of a free handle. */
typedef union {
    u32 allocationSize; /*!< Bytes of the arena block of an allocated handle. */
    u16 nextFreeHandle; /*!< Next handle on the free list, or zero at the end. */
} ResourceHandleState;

/** Entry of the movable handle table. */
typedef struct {
    void *data;                /*!< Arena block of the handle, or null while the handle is free. */
    ResourceHandleState state; /*!< Allocation size or free-list link. */
} ResourceHandleEntry;

/** Header of a free arena block, linked in address order. */
typedef struct ResourceHeapFreeBlock {
    u32 size;                           /*!< Bytes of the free extent, including this header. */
    struct ResourceHeapFreeBlock *next; /*!< Next free block at a higher address, or null. */
} ResourceHeapFreeBlock;

/** Zero-size list head whose next pointer is the first free arena block.
 * @ghidraAddress USA: 0x8015c8c0 */
extern ResourceHeapFreeBlock g_adMovableResourceFreeListSentinel;

/** Move live allocations into the earliest free extent and merge adjacent free blocks.
 * Each moved allocation keeps its handle; the free-list head is advanced past its new location.
 * @pre The free list describes a valid arena and each live allocation immediately following a
 * free extent belongs to a handle table entry. Otherwise the original search may not terminate.
 * @ghidraAddress USA: 0x80061470
 */
void CompactMovableResourceHeap(void);

/** Sum the free arena blocks.
 * @param total Receives the bytes of every free block.
 * @param largest Receives the bytes of the largest free block.
 * @param count Receives the number of free blocks.
 * @ghidraAddress USA: 0x80061580 */
void GetResourceHeapFreeSpaceStatistics(u32 *total, u32 *largest, u32 *count);

/** Number of LZHUF stream DMA transfers submitted and not yet received.
 * @ghidraAddress USA: 0x80157a10 */
extern s32 g_nPendingResourceStreamDmaTransfers;

/** Completion queue of the PI DMA transfers of the resource loaders.
 * @ghidraAddress USA: 0x801676c8 */
extern OSMesgQueue g_adPiDmaCompletionQueue;

/** Wait for every pending LZHUF stream DMA transfer to complete.
 * @ghidraAddress USA: 0x80056d1c */
void DrainResourceStreamTransfers(void);

/** Reserve permanent storage from the end of the last free arena block.
 * A block with less than eight spare bytes after the request is unlinked and returned whole.
 * @param size Requested byte count, rounded up to 16 bytes.
 * @return Permanent storage, or null when the last free block is too small.
 * @ghidraAddress USA: 0x80061318 */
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

/** Return the block of a movable handle to the arena and the handle to the free list.
 * The block merges with adjacent free blocks.
 * @param handle Allocated handle.
 * @ghidraAddress USA: 0x80061398 */
void FreeMovableResourceHandle(u16 handle);

/** Movable handle table of RESOURCE_HANDLE_COUNT entries in the main resource arena.
 * @ghidraAddress USA: 0x8015c8b8 */
extern ResourceHandleEntry *g_pMovableResourceHandleEntries;

/** First free handle, or zero when every handle is allocated.
 * @ghidraAddress USA: 0x8015c8bc */
extern u16 g_wMovableResourceFreeHandleHead;

/** Look up the storage of a movable handle.
 * @param handle Handle to look up, not range checked.
 * @return Current block of the handle, or null for a free handle.
 * @ghidraAddress USA: 0x800615dc */
void *GetResourceHandlePointer(u16 handle);

/** Look up the size of the block of a movable handle.
 * @param handle Handle to look up, not range checked.
 * @return Bytes of the block, or zero for a free handle.
 * @ghidraAddress USA: 0x800615fc */
u32 GetResourceHandleAllocationSize(u16 handle);

/** Archive index in permanent storage, g_dwResourceArchiveEntryCount entries long.
 * @ghidraAddress USA: 0x80096218 */
extern ResourceArchiveEntry *g_pResourceArchiveIndex;

/** Look up the decoded size of an archive resource.
 * @param index Resource index, not range checked.
 * @return Decoded size in bytes.
 * @ghidraAddress USA: 0x80061628 */
u32 GetResourceDecodedSize(u32 index);

#endif
