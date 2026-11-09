#ifndef XG1_N64_LIBULTRA_PFSCHECKER_H
#define XG1_N64_LIBULTRA_PFSCHECKER_H

#include "io.h"

/** Maximum number of file records in the Controller Pak directory. */
#define PFS_CHECKER_DIRECTORY_ENTRIES 16
/** Bank value indicating that no inode table has been cached. */
#define PFS_CHECKER_INVALID_BANK 0xff
/** Status bit recording that the last successful check removed damaged files. */
#define PFS_CHECKER_REPAIRED 2
/** Number of coarse destination-page buckets used by the reference map. */
#define PFS_CHECKER_REFERENCE_BUCKETS 256

/**
 * Cached inode table and coarse map of references between Controller Pak banks.
 *
 * Bucket bank modulo eight times 32 plus page divided by four records the source
 * banks with links to that bucket. Each source bank selects its bit modulo eight.
 */
typedef struct {
    __OSInode inode; /*!< Inode table for the bank identified by bank. */
    u8 bank;         /*!< Cached bank index, or PFS_CHECKER_INVALID_BANK when invalid. */
    u8 bankMask[PFS_CHECKER_REFERENCE_BUCKETS]; /*!< Source bank bits per destination bucket. */
} PfsPageReferenceCache;

/**
 * Validate file chains, remove damaged directory entries and reclaim unused pages.
 *
 * Filename bytes remain intact when a file record is cleared. Inode reads reporting
 * PFS_ERR_INCONSISTENT are accepted so that their contents can be repaired.
 *
 * @param pfs Initialised Controller Pak handle with at most 16 directory entries.
 * @return Zero on success, otherwise the first unrecoverable Pak operation error.
 * @pre pfs and its message queue are valid and its bank metadata describes the inserted Pak.
 * @ghidraAddress USA: 0x8008ed30
 */
s32 osPfsChecker(OSPfs *pfs);

/**
 * Reload the inserted Pak ID, label, bank count, and filesystem block locations.
 * Repair invalid ID copies when possible and reject an unsupported device. Select
 * bank zero before reading. Errors may occur after the handle has been updated.
 *
 * @param pfs Valid Controller Pak handle whose queue and channel are already configured.
 * @return Zero on success, otherwise a Pak operation or identification error.
 * @ghidraAddress USA: 0x8008c054
 */
s32 __osGetId(OSPfs *pfs);

/**
 * Build the cross-bank reference map and invalidate its cached inode table.
 *
 * Each bucket covers four destination pages and groups bank indices modulo eight.
 *
 * @param pfs Valid handle describing the Pak banks and first usable primary-bank page.
 * @param cache Writable cache with storage for all destination buckets.
 * @return Zero on success, otherwise an unrecoverable inode-read error.
 * @ghidraAddress USA: 0x8008f3f4
 */
s32 BuildControllerPakCrossBankReferenceMap(OSPfs *pfs, PfsPageReferenceCache *cache);

/**
 * Count inode links to a page, stopping when two references have been found.
 *
 * @param pfs Valid handle describing the inserted Pak.
 * @param page Destination bank and page to inspect; page must identify a usable inode entry.
 * @param cache Cross-bank map built for this Pak; its cached inode table may be replaced.
 * @return Zero, one or two references, or an unrecoverable inode-read error.
 * @ghidraAddress USA: 0x8008f5a8
 */
s32 CountControllerPakPageReferences(OSPfs *pfs, __OSInodeUnit page, PfsPageReferenceCache *cache);

#endif
