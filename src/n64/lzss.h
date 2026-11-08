#ifndef XG1_LZSS_H
#define XG1_LZSS_H

#include "ultratypes.h"

/** Compressed-input limit for the wrapper without an encoded byte count. */
enum {
    LZSS_WRAPPER_COMPRESSED_LIMIT = 0x7fffffff /*!< Maximum positive signed 32-bit byte count. */
};

/** Sixteen-byte ROM asset descriptor shared by compressed and direct-copy loaders. */
typedef struct {
    u32 romAddress;   /*!< PI device address of the asset or compressed resource header. */
    u32 romSize;      /*!< Byte count copied and allocated by the uncompressed loader. */
    u32 headerOffset; /*!< Low 24 bits locate the relocation header in an uncompressed allocation.
                       */
    u32 segmentSelector; /*!< Segment index encoded in regenerated RSP segment commands. */
} RomAssetDescriptor;

/** Twelve-byte asset header; loaders convert root from its low-24-bit offset to a CPU pointer. */
typedef struct {
    void *root; /*!< Packed root offset before loading, relocated asset root afterwards. */
    u32 pointerRelocationsOffset; /*!< Low-24-bit offset of offset/mask pairs; zero omits the table.
                                   */
    u32 segmentCommandsOffset; /*!< Low-24-bit offset of segment-command locations; zero omits it.
                                */
} RelocatedAssetHeader;

/**
 * Allocate and decode a compressed asset, relocate its tables and root, and write back caches.
 * @param descriptor Readable ROM asset descriptor with a valid compressed resource address.
 * @return Header at the start of the decoded allocation, with its root relocated.
 * @pre Heap and DMA services are initialised and allocation succeeds. The decoded asset has
 * valid relocation tables and writable pointer and graphics-command locations.
 * @ghidraAddress USA: 0x8004d8f4
 */
RelocatedAssetHeader *LoadRelocatedLzssAsset(RomAssetDescriptor *descriptor);

/**
 * DMA-copy an uncompressed asset into the main arena and relocate its header, tables, and root.
 * @param descriptor Readable descriptor with ROM byte count and a low-24-bit header offset.
 * @return Relocated header inside the allocation. Arena overflow traps and returns null if resumed.
 * @pre Arena, PI DMA, and completion queue services are initialised and exclusive. The source
 * asset has valid relocation tables and offsets. DMA and completion results are not checked.
 * @ghidraAddress USA: 0x8004da70
 */
RelocatedAssetHeader *LoadUncompressedRelocatedAsset(RomAssetDescriptor *descriptor);

/**
 * Relocate masked pointer fields and rebuild RSP segment commands without changing header->root.
 * @param header Readable header whose optional table offsets refer to assetBase.
 * @param descriptor Readable descriptor supplying the segment selector for regenerated commands.
 * @param assetBase Writable allocation base used for low-24-bit offset relocation.
 * @pre Each present table terminates with a zero location word. Pointer records have location
 * and mask words; segment records have one location word. All target locations are writable.
 * The caller converts the root separately and performs required cache writeback afterwards.
 * @ghidraAddress USA: 0x8004d7a4
 */
void RelocatePackedAssetPointers(RelocatedAssetHeader *header,
                                 RomAssetDescriptor *descriptor,
                                 u8 *assetBase);

/**
 * Decode a ROM LZSS stream through two shared 1024-byte DMA banks and a 4096-byte history.
 * Flags are consumed low bit first; one selects a literal and zero selects a two-byte match.
 * Match position has twelve bits and match length is the low nibble plus three. Initial history
 * bytes zero through 4077 are zero; the next write is at 4078. Input exhaustion exits at any
 * token byte. Pending transfers are drained before return, including after an early literal exit.
 * @param romAddress Compressed PI device address, advanced by actual prefetched byte counts.
 * @param destination Writable output with enough capacity for the original token-loop behaviour.
 * @param decodedSize Signed output threshold tested after each emitted byte, even if nonpositive.
 * @param compressedSize Input byte count, with each transfer rounded up to eight bytes for DMA.
 * @pre Shared DMA buffers, I/O message, and completion queue are initialised and used exclusively.
 * The ROM range permits aligned DMA reads beyond the final compressed byte. Back-references
 * access initialised history. Output counters fit s32. A match meeting decodedSize stops only
 * that match and continues decoding; a literal meeting the threshold exits the entire routine.
 * Destination capacity covers bytes emitted after a match meets the threshold. No status or
 * decoded-byte count is returned, and DMA submission and message errors are not checked.
 * @ghidraAddress USA: 0x80056fac
 */
void DecodeLzssStream(u32 romAddress, u8 *destination, s32 decodedSize, u32 compressedSize);

/**
 * Decode with a compressed-input limit of the maximum positive signed 32-bit integer.
 * @param romAddress Compressed PI device address.
 * @param destination Writable byte destination with the capacity required by DecodeLzssStream.
 * @param decodedSize Signed output threshold, forwarded without adjustment.
 * @pre DecodeLzssStream preconditions apply; the actual compressed size is not supplied.
 * @ghidraAddress USA: 0x80058594
 */
void DecompressLzssRomStream(u32 romAddress, void *destination, s32 decodedSize);

#endif
