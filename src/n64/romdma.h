#ifndef XG1_ROMDMA_H
#define XG1_ROMDMA_H

#include "n64/romdmabuffered.h"
#include "ultratypes.h"

/** Size of the aligned ROM block staged for an unaligned PI DMA request. */
enum {
    ROM_DMA_UNALIGNED_BLOCK_BYTES = 64 /*!< PI block size used by the staging DMA. */
};

/** @ghidraAddress USA: 0x8004d128 */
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

/** @ghidraAddress USA: 0x8004d714 */
void LoadLzhufResourceToBuffer(u32 romAddress, u32 *destination);

#endif
