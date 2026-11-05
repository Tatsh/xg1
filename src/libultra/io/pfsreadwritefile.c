#include "io.h"

s32 __osPfsGetNextPage(OSPfs *pfs, u8 *bank, __OSInode *inode, __OSInodeUnit *page) {
    s32 result;

    if (page->inode_t.bank != *bank) {
        *bank = page->inode_t.bank;
        result = __osPfsRWInode(pfs, inode, PFS_READ, *bank);
        if (result != 0) {
            return result;
        }
    }
    *page = inode->inode_page[page->inode_t.page];
    if (!(page->ipage >= pfs->inode_start_page && page->inode_t.bank < pfs->banks &&
          page->inode_t.page > 0 && page->inode_t.page < PFS_INODE_SIZE_PER_PAGE)) {
        if (page->ipage == PFS_EOF) {
            return PFS_ERR_INVALID;
        }
        return PFS_ERR_INCONSISTENT;
    }
    return 0;
}
