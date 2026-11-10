#include "n64/libultra/include/pfsdeletefile.h"

s32 osPfsDeleteFile(OSPfs *pfs, u16 companyCode, u32 gameCode, u8 *gameName, u8 *extensionName) {
    s32 fileNumber;
    int index;
    s32 result;
    __OSInode inode;
    __OSDir directory;
    u16 sum = 0;
    __OSInodeUnit lastPage;
    u8 startPage;
    u8 bank;

    if (companyCode == 0 || gameCode == 0) {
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
    result = osPfsFindFile(pfs, companyCode, gameCode, gameName, extensionName, &fileNumber);
    if (result != 0) {
        return result;
    }
    if (fileNumber == -1) {
        return PFS_ERR_INVALID;
    }
    result =
        __osContRamRead(pfs->queue, pfs->channel, pfs->dir_table + fileNumber, (u8 *)&directory);
    if (result != 0) {
        return result;
    }

    startPage = directory.start_page.inode_t.page;
    for (bank = directory.start_page.inode_t.bank; bank < pfs->banks;) {
        result = __osPfsRWInode(pfs, &inode, PFS_READ, bank);
        if (result != 0) {
            return result;
        }
        result = __osPfsReleasePages(
            pfs, &inode, startPage, &sum, bank, &lastPage, PFS_RELEASE_FIRST_PAGE);
        if (result != 0) {
            return result;
        }
        result = __osPfsRWInode(pfs, &inode, PFS_WRITE, bank);
        if (result != 0) {
            return result;
        }
        if (lastPage.ipage == PFS_EOF) {
            break;
        }
        bank = lastPage.inode_t.bank;
        startPage = lastPage.inode_t.page;
    }
    if (bank >= pfs->banks) {
        return PFS_ERR_INCONSISTENT;
    }

    directory.game_code = 0;
    directory.company_code = 0;
    directory.start_page.ipage = 0;
    directory.data_sum = 0;
    for (index = 0; index < (int)sizeof(directory.game_name); index++) {
        directory.game_name[index] = 0;
    }
    for (index = 0; index < (int)sizeof(directory.ext_name); index++) {
        directory.ext_name[index] = 0;
    }
    directory.status = 0;
    result = __osContRamWrite(
        pfs->queue, pfs->channel, pfs->dir_table + fileNumber, (u8 *)&directory, 0);
    return result;
}
