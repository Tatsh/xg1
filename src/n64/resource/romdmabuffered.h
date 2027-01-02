#ifndef XG1_N64_ROMDMABUFFERED_H
#define XG1_N64_ROMDMABUFFERED_H

/**
 * @file
 * ROM reads through the two resource stream DMA buffers.
 */

#include "ultratypes.h"

/** PI transfer extent alignment for buffered resource reads. */
enum {
    ROM_DMA_BUFFER_ALIGNMENT = 8 /*!< Round each physical transfer up to eight bytes. */
};

/** Copy ROM bytes through alternating 1024-byte PI DMA banks.
 * Reset the shared pending-transfer count, prefetch bank one, and alternate readable banks.
 * Wait for the current transfer before scheduling the next bank and copying completed data.
 * Physical transfers round up to eight bytes; ROM and destination positions advance by logical
 * byte counts. Rounded trailing bytes are never copied to the destination. A zero size resets
 * the pending count without invoking DMA, cache, message, or copy services. Service return codes
 * are ignored. The final transfer is consumed before the function returns.
 * @param romAddress ROM byte address of the first logical byte; use a valid PI source alignment.
 * @param size Number of logical bytes to copy, with at most 1024 bytes per bank.
 * @param destination Writable storage for size bytes; null is permitted only when size is zero.
 * @pre PI services and the shared completion queue are initialised. The shared stream banks and
 * request object are exclusively available, without an outstanding transfer. Destination storage
 * is disjoint from the banks and shared control state. ROM permits each rounded physical read,
 * including trailing bytes beyond the logical extent. Address arithmetic does not wrap.
 * @ghidraAddress USA: 0x80056d74
 */
void ReadRomWithDoubleBufferedDma(u32 romAddress, u32 size, void *destination);

#endif
