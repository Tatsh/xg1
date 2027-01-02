#ifndef XG1_N64_LIBULTRA_PFSDELETEFILE_H
#define XG1_N64_LIBULTRA_PFSDELETEFILE_H

/**
 * @file
 * The SDK routines that delete a Controller Pak file and release its chain of pages.
 */

#include "io.h"

/** Whether chain release frees its initial page before calculating its checksum. */
enum {
    PFS_KEEP_FIRST_PAGE = 0,   /*!< Preserve the initial inode entry during its first checksum. */
    PFS_RELEASE_FIRST_PAGE = 1 /*!< Free the initial inode entry before its first checksum. */
};

/** Release inode entries while accumulating page checksums and reporting continuation.
 * Inspect the initial successor before modifying the table. Reject a non-EOF successor whose
 * page is below the bank-dependent first data page. Publish the initial successor to lastPage,
 * optionally free the initial entry, and calculate its checksum. EOF then returns successfully.
 * While the encoded bank/page word is at least inode_start_page, follow the page index through
 * the supplied table, free its predecessor, and calculate its checksum. Compare the newly read
 * successor bank with bank after each checksum; a difference stops traversal. If the remaining
 * encoded word meets the threshold, also free its page index in the supplied table, including
 * when the word identifies another bank. Publish the remaining word to lastPage.
 * @param pfs Writable SDK handle forwarded to checksum I/O; the active bank may change.
 * @param inode Writable complete 128-entry table for the bank being processed.
 * @param startPage Initial page index within the supplied inode table.
 * @param sum Writable sixteen-bit checksum accumulator updated by __osBlockSum.
 * @param bank Logical bank byte used for checksums and continuation comparisons.
 * @param lastPage Writable continuation output. Initial validation failure preserves its value;
 * a checksum error preserves the initial successor already published, even after later frees.
 * @param releaseFirst Exactly PFS_RELEASE_FIRST_PAGE frees the initial entry; other values
 * preserve the initial entry during its first checksum. Later predecessor frees are unconditional.
 * @return Zero on success, PFS_ERR_INCONSISTENT for initial validation failure, or a checksum
 * error.
 * @pre Handle, table, accumulator, and output are valid, disjoint, and accessed serially. Every
 * page index used through a link is below PFS_INODE_SIZE_PER_PAGE, inode_start_page is valid,
 * and traversal terminates. Checksum failures can follow partial inode and accumulator updates.
 * The function modifies memory without writing the inode table back to the Pak.
 * @ghidraAddress USA: 0x8008cdb0
 */
s32 __osPfsReleasePages(OSPfs *pfs,
                        __OSInode *inode,
                        u8 startPage,
                        u16 *sum,
                        u8 bank,
                        __OSInodeUnit *lastPage,
                        s32 releaseFirst);

/**
 * Delete the Pak file identified by company, game, name, and extension.
 * @param[in,out] pfs Initialised Pak handle; its selected bank may change.
 * @param companyCode Nonzero sixteen-bit company identifier.
 * @param gameCode Nonzero game identifier.
 * @param gameName Readable sixteen-byte encoded game name.
 * @param extensionName Readable four-byte encoded extension.
 * @return Zero on success, or an SDK validation, identity, lookup, or storage error.
 * @pre Caller serialises Pak access. Handle and identity buffers remain valid throughout the
 * synchronous operation. Storage errors can occur after partial Pak metadata updates.
 * Only the new-pack identity-check error stops deletion; other identity-check errors are ignored.
 * A successful lookup must provide a valid directory index. Page chains must terminate, and
 * every traversed bank must be below the bank count. Inode writes precede the directory write
 * and are not rolled back on failure. The directory's stored byte at offset nine is preserved
 * during deletion.
 * @ghidraAddress USA: 0x8008cad0
 */
s32 osPfsDeleteFile(OSPfs *pfs, u16 companyCode, u32 gameCode, u8 *gameName, u8 *extensionName);

#endif
