#include "n64/libultra/include/pfsdeclarepage.h"

s32 __osPfsDeclearPage(OSPfs *pfs,
                       __OSInode *inode,
                       s32 pages,
                       s32 *firstPage,
                       u8 bank,
                       s32 *allocated,
                       s32 *lastPage) {
    s32 page;
    s32 startPage, previousPage;
    u8 clear[BLOCKSIZE];
    s32 byte;
    s32 result = 0;
    s32 offset;

    offset = bank > 0 ? PFS_BANK_START_PAGE : pfs->inode_start_page;
    for (page = offset; page < PFS_INODE_SIZE_PER_PAGE; page++) {
        if (inode->inode_page[page].ipage == PFS_PAGE_NOT_USED) {
            break;
        }
    }
    if (page == PFS_INODE_SIZE_PER_PAGE) {
        *firstPage = -1;
        return result;
    }
    for (byte = 0; byte < BLOCKSIZE; byte++) {
        clear[byte] = 0;
    }
    startPage = page;
    *allocated = 1;
    previousPage = page;
    page++;
    while (pages > *allocated && page < PFS_INODE_SIZE_PER_PAGE) {
        if (inode->inode_page[page].ipage == PFS_PAGE_NOT_USED) {
            inode->inode_page[previousPage].inode_t.bank = bank;
            inode->inode_page[previousPage].inode_t.page = page;
            result = __osClearPage(pfs, previousPage, clear, bank);
            if (result != 0) {
                return result;
            }
            previousPage = page;
            (*allocated)++;
        }
        page++;
    }
    *firstPage = startPage;
    if (page == PFS_INODE_SIZE_PER_PAGE && pages > *allocated) {
        *lastPage = previousPage;
        return result;
    } else {
        inode->inode_page[previousPage].ipage = PFS_EOF;
        result = __osClearPage(pfs, previousPage, clear, bank);
        *lastPage = 0;
        return result;
    }
}
