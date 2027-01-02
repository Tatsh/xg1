#ifndef XG1_N64_LIBULTRA_PFSCHECKER_H
#define XG1_N64_LIBULTRA_PFSCHECKER_H

/**
 * @file
 * The SDK routine that checks and repairs the Controller Pak file system, with its limits and
 * the inode cache it uses.
 */

#include "io.h"
#include "n64/libultra/include/pfsidentify.h"

/** Maximum number of file records in the Controller Pak directory. */
#define PFS_CHECKER_DIRECTORY_ENTRIES 16
/** Bank value indicating that no inode table has been cached. */
#define PFS_CHECKER_INVALID_BANK 0xff
/** Status bit recording that the last successful check removed damaged files. */
#define PFS_CHECKER_REPAIRED 2
/** Number of coarse destination-page buckets used by the reference map. */
#define PFS_CHECKER_REFERENCE_BUCKETS 256
/** Number of destination pages grouped in a reference-map bucket. */
#define PFS_CHECKER_PAGES_PER_BUCKET 4
/** Number of bank indices represented by each reference-map mask byte. */
#define PFS_CHECKER_BANKS_PER_MASK 8
/** Saturated reference count indicating a shared page. */
#define PFS_CHECKER_REFERENCE_LIMIT 2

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
 * Inode links must produce map indices below PFS_CHECKER_REFERENCE_BUCKETS. Page bytes below
 * PFS_INODE_SIZE_PER_PAGE suffice; the original does not check arbitrary corrupt bucket indices.
 * @ghidraAddress USA: 0x8008ed30
 */
s32 osPfsChecker(OSPfs *pfs);

#endif
