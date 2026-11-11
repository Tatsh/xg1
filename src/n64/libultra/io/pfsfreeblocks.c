#include "n64/libultra/include/io.h"

s32 osPfsFreeBlocks(OSPfs *pfs, s32 *bytes) {
    s32 page;
    s32 freePages = 0;
    __OSInode inode;
    s32 result = 0;
    u8 bank;
    s32 firstPage;

    if (!(pfs->status & PFS_INITIALIZED)) {
        return PFS_ERR_INVALID;
    }
    if (__osCheckId(pfs) == PFS_ERR_NEW_PACK) {
        return PFS_ERR_NEW_PACK;
    }
    bank = 0;
    for (; bank < pfs->banks; bank++) {
        result = __osPfsRWInode(pfs, &inode, PFS_READ, bank);
        if (result != 0) {
            return result;
        }
        if (bank > PFS_PRIMARY_BANK) {
            firstPage = PFS_BANK_START_PAGE;
        } else {
            firstPage = pfs->inode_start_page;
        }
        for (page = firstPage; page < PFS_INODE_SIZE_PER_PAGE; page++) {
            if (inode.inode_page[page].ipage == PFS_PAGE_NOT_USED) {
                freePages++;
            }
        }
    }
    *bytes = (freePages * PFS_ONE_PAGE) * BLOCKSIZE;
    return 0;
}
