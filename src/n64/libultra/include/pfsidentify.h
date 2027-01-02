#ifndef XG1_N64_LIBULTRA_PFSIDENTIFY_H
#define XG1_N64_LIBULTRA_PFSIDENTIFY_H

/**
 * @file
 * The SDK routines that detect a Controller Pak, read and verify its identity blocks, and
 * initialise its file-system handle, with their status codes and page geometry.
 */

#include "n64/libultra/include/pfsrepairpackid.h"

/** Accessory-identification status codes and filesystem page geometry. */
enum {
    PFS_ERR_NOPACK = 1,            /*!< No Controller Pak is connected to the selected port. */
    PFS_ERR_CONTRFAIL = 4,         /*!< Accessory address or block-data CRC failure. */
    PFS_ERR_DEVICE = 11,           /*!< The attached device is not a usable Controller Pak. */
    PFS_LABEL_AREA = 7,            /*!< Label block within the reserved header page. */
    PFS_DIRECTORY_PAGES = 2,       /*!< Pages occupied by the sixteen directory records. */
    PFS_RESERVED_HEADER_PAGES = 1, /*!< Pages before the first primary inode table. */
    PFS_INODE_TABLE_COPIES = 2     /*!< Primary and mirrored inode tables for each bank. */
};

/** Identify a Controller Pak and initialise its SDK connection and filesystem metadata.
 * Obtain SI access for the status query and release access before checking its result. A
 * failed query preserves the handle. Otherwise publish queue/channel, clear status, and select
 * bank zero. The original checksums an uninitialised local ID buffer without first reading an
 * identity block. A checksum mismatch invokes redundant-copy recovery. Behaviour can depend
 * on incoming stack contents; the buffer must not be silently initialised or filled by a read.
 * Repair a missing memory-device flag and reject a repaired ID still missing that flag.
 * Copy the selected ID, derive filesystem tables, read the label, and run the filesystem
 * checker. Set PFS_INITIALIZED after the checker returns, including when it reports an error.
 * @param queue Initialised SI completion queue with exclusive transaction access.
 * @param pfs Writable complete SDK handle for the selected controller port.
 * @param channel Controller port, zero through three.
 * @return Zero on successful identification, or an SDK accessory/filesystem status.
 * @pre Queue and controller services are initialised. Handle and queue storage are disjoint.
 * Failure may partially update the handle or device. Repair and checksum recovery satisfy
 * their SDK contracts. Callers must examine the return status even if PFS_INITIALIZED is set.
 * @ghidraAddress USA: 0x8008eac0
 */
s32 osPfsInitPak(OSMesgQueue *queue, OSPfs *pfs, s32 channel);

/** Query Controller Pak presence and status through the shared PIF packet.
 * Send a status request, perform write/read SI DMA with blocking completion waits, then decode
 * all controller statuses. The DMA results are assigned without early error checks.
 * @param queue Initialised SI completion queue.
 * @param channel Controller status index zero through three.
 * @return PFS_ERR_NEW_PACK for simultaneous inserted/removed flags, PFS_ERR_NOPACK for a
 * controller error or absent Pak, PFS_ERR_CONTRFAIL for an address CRC error, or the last
 * read-DMA status. Accessory-status errors take precedence over the DMA result.
 * @pre Caller provides exclusive SI access, a usable completion queue, and eventual DMA
 * notifications. Shared PIF state is initialised. This routine does not acquire SI access.
 * @ghidraAddress USA: 0x8008f9f0
 */
s32 __osPfsGetStatus(OSMesgQueue *queue, s32 channel);

/** Recover a checksum-valid redundant identity and rewrite its other copies.
 * Select bank zero if needed, then try identity copies one through three, skipping the first
 * physical copy. Copy the first checksum-valid candidate to each other identity block with
 * forced writes. A read error stops the search immediately. Writes have no rollback.
 * @param pfs Writable initialised connection with valid queue, channel, and active-bank byte.
 * @param id Writable complete identity block overwritten by each candidate read.
 * @return Zero after all replacement writes, PFS_ERR_ID_FATAL when no candidate checksum is
 * valid, or the first checked selection, read, or replacement-write error.
 * @pre ID storage is disjoint from the handle and internal I/O scratch. Caller serialises Pak
 * access. This checksum check does not establish that the device flag or bank count is valid.
 * @ghidraAddress USA: 0x8008bebc
 */
s32 __osCheckPackId(OSPfs *pfs, __OSPackId *id);

/** Reload and, when necessary, repair the inserted Pak identity and filesystem geometry.
 * If activebank is nonzero, clear it before selecting bank zero; a failed selection leaves
 * the cleared byte visible. Read the primary ID, check both checksums, and recover a redundant
 * copy on mismatch. A fatal redundant-ID error invokes repair. Repair a selected ID missing
 * the memory-device flag and reject a repaired ID that still lacks the flag. A fatal-error
 * repair followed by a missing flag can invoke repair again with the same ID buffer as both
 * input and output.
 * Copy the selected ID, version and bank count, derive filesystem table locations, then read
 * the label. Label failure preserves the already-published ID and geometry. Status is preserved;
 * this routine neither runs the filesystem checker nor sets PFS_INITIALIZED.
 * @param pfs Writable complete handle with a valid queue, controller channel and bank state.
 * @return Zero after label loading; the first checked selection/read/recovery/repair error,
 * or PFS_ERR_DEVICE when the final repaired ID does not identify writable memory.
 * @pre Caller serialises access to the selected Pak. Transport and repair dependencies satisfy
 * their SDK contracts. They may partially update the handle and device before returning errors.
 * Handle, queue and internal transport storage are disjoint. No rollback is performed.
 * @ghidraAddress USA: 0x8008c054
 */
s32 __osGetId(OSPfs *pfs);

/** Repair a Controller Pak identity when necessary and reload its filesystem metadata.
 * Clear a nonzero active bank before selecting bank zero. Read the primary identity and check
 * both checksums. Recover a redundant copy on mismatch; PFS_ERR_ID_FATAL invokes repair.
 * Repair an identity missing PFS_DEVICE_MEMORY, including a second repair with identical input
 * and output pointers when fatal-error repair produced an identity without the memory flag.
 * Copy the selected ID, version, bank count, and derived table locations before reading the
 * label. A label error preserves published metadata and any partial label writes. Status is
 * preserved; the filesystem checker is not called and PFS_INITIALIZED is not set.
 * @param pfs Writable complete SDK handle with a valid queue, controller channel, and bank state.
 * @return Zero after label loading; the first checked selection, read, recovery, or repair error;
 * or PFS_ERR_DEVICE when the final repaired identity lacks PFS_DEVICE_MEMORY.
 * @pre Caller serialises access to the selected Controller Pak. Handle, queue, and internal
 * transport storage are disjoint. Dependencies satisfy their SDK contracts. Repair may overwrite
 * identity blocks and probe data; errors do not roll back prior device or handle writes.
 * @ghidraAddress USA: 0x8008f790
 */
s32 osPfsRepairId(OSPfs *pfs);

#endif
