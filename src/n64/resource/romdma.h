#ifndef XG1_ROMDMA_H
#define XG1_ROMDMA_H

/**
 * @file
 * Blocking PI DMA reads from the cartridge into the work heap and caller storage.
 */

#include "n64/resource/romdmabuffered.h"
#include "ultratypes.h"

/** DMA a ROM block into a 16-byte-aligned main resource heap allocation.
 * An allocation past the race depth buffer enters the platform debugger, then attempts the
 * transfer with a null destination if execution resumes.
 * @param romAddress ROM offset used as the PI DMA device address.
 * @param size Number of bytes to transfer; heap allocation rounds this upward to 16 bytes.
 * @return Heap allocation start, or null after a resumed allocation breakpoint.
 * @pre The heap cursor and PI DMA completion queue are initialized; the ROM range is valid.
 * @ghidraAddress USA: 0x8004d3c4
 */
void *LoadRomBlockIntoHeap(u32 romAddress, u32 size);

/** Size of the aligned ROM block staged for an unaligned PI DMA request. */
enum {
    ROM_DMA_UNALIGNED_BLOCK_BYTES = 64 /*!< PI block size used by the staging DMA. */
};

/** Invalidate the destination in the data cache and DMA a ROM range into it, waiting for the
 * transfer.
 * @param romAddress ROM offset used as the PI DMA device address.
 * @param destination Storage for size bytes, aligned for PI DMA.
 * @param size Number of bytes to transfer.
 * @return Result of osRecvMesg on the completion queue.
 * @ghidraAddress USA: 0x8004d128 */
s32 ReadRomDmaBlocking(u32 romAddress, void *destination, u32 size);

/** Shared 64-byte staging buffer for ROM requests that begin off a PI block boundary.
 * @ghidraAddress USA: 0x801579c0
 */
extern u8 g_abRomDmaAlignmentBuffer[ROM_DMA_UNALIGNED_BLOCK_BYTES];

/** Read ROM bytes beginning at any address, waiting for each submitted DMA.
 * A 64-byte aligned staging DMA supplies the first partial block. Requests fitting
 * that block copy only their requested bytes and return. Requests crossing it copy
 * the remainder of the block, write back the data cache, and DMA the rest directly.
 * Aligned requests go straight to the destination. PI service statuses are ignored.
 * @param romAddress ROM byte address of the first requested byte.
 * @param destination Writable storage for size bytes.
 * @param size Requested byte count, normally positive.
 * @pre PI services and the shared completion queue are initialized. The ROM permits
 * the aligned 64-byte leading read, and the staging buffer is exclusively available.
 * Destination and staging storage do not overlap. A direct DMA uses valid PI alignment.
 * @ghidraAddress USA: 0x8004d1a8
 */
void ReadUnalignedRomDmaBlocking(u32 romAddress, void *destination, s32 size);

/** Decode an LZHUF resource whose first word is its decoded size into caller storage.
 * The first 16 bytes are read into the destination to obtain the size, then the stream after the
 * size word is decoded over them.
 * @param romAddress ROM offset of the decoded size word.
 * @param destination Storage for the decoded bytes, at least 16 bytes.
 * @ghidraAddress USA: 0x8004d714 */
void LoadLzhufResourceToBuffer(u32 romAddress, u32 *destination);

#endif
