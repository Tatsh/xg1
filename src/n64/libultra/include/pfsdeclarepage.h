#ifndef XG1_N64_LIBULTRA_PFSDECLAREPAGE_H
#define XG1_N64_LIBULTRA_PFSDECLAREPAGE_H

/**
 * @file
 * The SDK routine that allocates and links free pages of one Controller Pak bank.
 */

#include "n64/libultra/include/io.h"

/** Claim free pages from one Controller Pak bank, linking and clearing selected pages.
 * Bank zero starts at the handle's first data page; other banks start at page one. Select
 * entries marked PFS_PAGE_NOT_USED, in ascending order. The first selected page counts as
 * one even when pages is zero or negative. Initialise a zero block once and reuse it for
 * every page clear. Each intermediate link is published before clearing its predecessor.
 * If the bank ends before satisfying the request, publish the final selected page for the
 * caller to link across banks; that page is not terminated or cleared here. Otherwise,
 * terminate the final inode entry with PFS_EOF and clear its page.
 * @param pfs Writable initialised SDK handle forwarded to page clearing.
 * @param inode Writable complete 128-entry bank inode table.
 * @param pages Requested page count, compared as signed; normal allocation requires positive.
 * @param firstPage Writable first-page output. No free page writes minus one; an intermediate
 * clear error preserves its incoming value. Other paths publish the first selected page.
 * @param bank Logical bank byte; zero uses inode_start_page and nonzero uses page one.
 * @param allocated Writable selected-page count. No free page preserves its incoming value.
 * Selection starts at one; a further page increments the count only after its predecessor
 * clears successfully. A failed clear can therefore preserve an already published link.
 * @param lastPage Writable cross-bank continuation output. An incomplete bank writes the last
 * selected page; final termination writes zero even if its clear fails. No free page and
 * intermediate clear errors preserve the incoming value.
 * @return Zero when no free page exists, on a successful partial-bank allocation, or after a
 * successful final clear. Otherwise return the checked page-clear status without rollback.
 * @pre Inode, handle, and three output words are valid, disjoint allocations. The bank-zero
 * inode_start_page lies from one through 128 inclusive. SDK page clearing is serialised and
 * initialised for the selected bank. Every page buffer remains valid during synchronous I/O.
 * Inode changes are in memory; the caller remains responsible for persisting the inode table.
 * @ghidraAddress USA: 0x8008b1b4
 */
s32 __osPfsDeclearPage(OSPfs *pfs,
                       __OSInode *inode,
                       s32 pages,
                       s32 *firstPage,
                       u8 bank,
                       s32 *allocated,
                       s32 *lastPage);

#endif
