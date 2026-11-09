#include "n64/libultra/include/pfsfilestate.h"

s32 osPfsFileState(OSPfs *pfs, s32 fileNumber, OSPfsState *state) {
    s32 result;
    int pages;
    __OSInode inode;
    __OSDir directory;
    __OSInodeUnit page;
    int index;
    u8 bank;
    u8 start;

    if (fileNumber >= pfs->dir_size || fileNumber < 0) {
        return PFS_ERR_INVALID;
    }
    if (!(pfs->status & PFS_INITIALIZED)) {
        return PFS_ERR_INVALID;
    }
    if (__osCheckId(pfs) == PFS_ERR_NEW_PACK) {
        return PFS_ERR_NEW_PACK;
    }
    if (pfs->activebank != PFS_PRIMARY_BANK) {
        pfs->activebank = PFS_PRIMARY_BANK;
        result = __osPfsSelectBank(pfs);
        if (result != 0) {
            return result;
        }
    }
    result =
        __osContRamRead(pfs->queue, pfs->channel, pfs->dir_table + fileNumber, (u8 *)&directory);
    if (result != 0) {
        return result;
    }
    if (directory.company_code == 0 || directory.game_code == 0) {
        return PFS_ERR_INVALID;
    }
    if (directory.start_page.ipage < pfs->inode_start_page) {
        return PFS_ERR_INCONSISTENT;
    }

    pages = 0;
    start = directory.start_page.inode_t.page;
    bank = directory.start_page.inode_t.bank;
    while (bank < pfs->banks) {
        result = __osPfsRWInode(pfs, &inode, PFS_READ, bank);
        if (result != 0) {
            return result;
        }
        page = inode.inode_page[start];
        pages++;
        while (page.ipage >= pfs->inode_start_page) {
            pages++;
            page = inode.inode_page[page.inode_t.page];
            if (page.inode_t.bank != bank) {
                bank = page.inode_t.bank;
                start = page.inode_t.page;
                break;
            }
        }
        if (page.ipage == PFS_EOF) {
            break;
        }
    }
    if (page.ipage != PFS_EOF) {
        return PFS_ERR_INCONSISTENT;
    }

    state->file_size = pages * (PFS_ONE_PAGE * BLOCKSIZE);
    state->company_code = directory.company_code;
    state->game_code = directory.game_code;
    for (index = 0; index < (int)sizeof(directory.game_name); index++) {
        state->game_name[index] = directory.game_name[index];
    }
    for (index = 0; index < (int)sizeof(directory.ext_name); index++) {
        state->ext_name[index] = directory.ext_name[index];
    }
    return 0;
}
