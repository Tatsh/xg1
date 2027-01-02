#ifndef XG1_N64_LIBULTRA_DEVMGR_H
#define XG1_N64_LIBULTRA_DEVMGR_H

/**
 * @file
 * I/O message types and the thread routine of the SDK device manager that services PI DMA
 * requests.
 */

#include "n64/libultra/include/os.h"

/** Immediate return of an I/O message without DMA or access-token acquisition. */
#define OS_MESG_TYPE_LOOPBACK 10
/** DMA request from the default PI device to RDRAM. */
#define OS_MESG_TYPE_DMAREAD 11
/** DMA request from RDRAM to the default PI device. */
#define OS_MESG_TYPE_DMAWRITE 12
/** DMA request from the message's PI handle to RDRAM. */
#define OS_MESG_TYPE_EDMAREAD 15
/** DMA request from RDRAM to the message's PI handle. */
#define OS_MESG_TYPE_EDMAWRITE 16

/** Process queued PI DMA and disk requests indefinitely.
 * A blocking receive obtains each request. Ordinary DMA acquires the access token and invokes
 * the manager callback. Successful starts wait for an event, attempt nonblocking completion
 * notification, and return the token. Failed starts do not return the acquired token. Loopback
 * requests notify immediately; unsupported message types are discarded.
 * Disk read/write commands bypass message type dispatch, initialise sector transfer state,
 * acquire the token, mask PI interrupts, and start the disk buffer manager. Each event rereads
 * current handle and block selection. DMA-busy errors reset the buffer manager and restore
 * interrupts. Track reads may report two blocks. Completion returns the token and yields if
 * the final block index is one. Queue and raw-I/O status returns are ignored.
 * @param argument Valid OSDevMgr with initialised command, event, and access queues and DMA
 * callbacks. Every request supplies a writable OSIoMesg and valid completion queue. Disk requests
 * require a valid OSPiHandle, block index zero or one, and accessible sector buffers.
 * @pre The caller executes as the PI manager thread with access to PI and disk registers.
 * @return This routine does not return.
 * @ghidraAddress USA: 0x80091090
 */
void __osDevMgrMain(void *argument);

#endif
