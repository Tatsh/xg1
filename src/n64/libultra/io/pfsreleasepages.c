#include "n64/libultra/include/pfsdeletefile.h"

s32 __osPfsReleasePages(OSPfs *pfs,
                        __OSInode *inode,
                        u8 startPage,
                        u16 *sum,
                        u8 bank,
                        __OSInodeUnit *lastPage,
                        s32 releaseFirst) {
    __OSInodeUnit nextPage;
    __OSInodeUnit oldPage;
    s32 result = 0;
    s32 offset;

    nextPage = inode->inode_page[startPage];
    if (nextPage.ipage != PFS_EOF) {
        offset =
            nextPage.inode_t.bank > PFS_PRIMARY_BANK ? PFS_BANK_START_PAGE : pfs->inode_start_page;
    } else {
        offset = bank > PFS_PRIMARY_BANK ? PFS_BANK_START_PAGE : pfs->inode_start_page;
    }
    if (nextPage.inode_t.page < offset && nextPage.ipage != PFS_EOF) {
        return PFS_ERR_INCONSISTENT;
    }
    *lastPage = nextPage;
    if (releaseFirst == PFS_RELEASE_FIRST_PAGE) {
        inode->inode_page[startPage].ipage = PFS_PAGE_NOT_USED;
    }
    result = __osBlockSum(pfs, startPage, sum, bank);
    if (result != 0) {
        return result;
    }
    if (nextPage.ipage == PFS_EOF) {
        return 0;
    }
    while (nextPage.ipage >= pfs->inode_start_page) {
        oldPage = nextPage;
        nextPage = inode->inode_page[nextPage.inode_t.page];
        inode->inode_page[oldPage.inode_t.page].ipage = PFS_PAGE_NOT_USED;
        result = __osBlockSum(pfs, oldPage.inode_t.page, sum, bank);
        if (result != 0) {
            return result;
        }
        if (nextPage.inode_t.bank != bank) {
            break;
        }
    }
    if (nextPage.ipage >= pfs->inode_start_page) {
        inode->inode_page[nextPage.inode_t.page].ipage = PFS_PAGE_NOT_USED;
    }
    *lastPage = nextPage;
    return 0;
}
