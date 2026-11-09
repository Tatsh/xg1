#include "n64/libultra/include/pfsallocatefile.h"

#include "n64/libultra/include/pfsdeclarepage.h"

s32 osPfsAllocateFile(OSPfs *pfs,
                      u16 companyCode,
                      u32 gameCode,
                      u8 *gameName,
                      u8 *extensionName,
                      s32 byteCount,
                      s32 *fileNumber) {
    s32 startPage;
    s32 allocated;
    s32 lastPage;
    s32 oldLastPage = 0;
    s32 index;
    s32 result = 0;
    s32 pages;
    __OSInode inode;
    __OSInode backupInode;
    __OSDir directory;
    u8 bank;
    u8 oldBank = 0;
    s32 firstAllocation = 0;
    s32 bytes;
    __OSInodeUnit firstPage;

    if (companyCode == 0 || gameCode == 0) {
        return PFS_ERR_INVALID;
    }
    pages = (byteCount + PFS_ONE_PAGE * BLOCKSIZE - 1) / (PFS_ONE_PAGE * BLOCKSIZE);
    if (!(pfs->status & PFS_INITIALIZED)) {
        return PFS_ERR_INVALID;
    }
    if (__osCheckId(pfs) == PFS_ERR_NEW_PACK) {
        return PFS_ERR_NEW_PACK;
    }
    result = osPfsFindFile(pfs, companyCode, gameCode, gameName, extensionName, fileNumber);
    if (result != 0 && result != PFS_ERR_INVALID) {
        return result;
    }
    if (*fileNumber != -1) {
        return PFS_ERR_EXIST;
    }
    result = osPfsFreeBlocks(pfs, &bytes);
    if (byteCount > bytes) {
        return PFS_DATA_FULL;
    }
    if (pages != 0) {
        result = osPfsFindFile(pfs, 0, 0, 0, 0, fileNumber);
        if (result != 0 && result != PFS_ERR_INVALID) {
            return result;
        }
        if (*fileNumber == -1) {
            return PFS_DIR_FULL;
        }
        for (bank = 0; bank < pfs->banks; bank++) {
            result = __osPfsRWInode(pfs, &inode, PFS_READ, bank);
            if (result != 0) {
                return result;
            }
            result =
                __osPfsDeclearPage(pfs, &inode, pages, &startPage, bank, &allocated, &lastPage);
            if (result != 0) {
                return result;
            }
            if (startPage != -1) {
                if (firstAllocation == 0) {
                    firstPage.inode_t.page = startPage;
                    firstPage.inode_t.bank = bank;
                } else {
                    backupInode.inode_page[oldLastPage].inode_t.bank = bank;
                    backupInode.inode_page[oldLastPage].inode_t.page = startPage;
                    result = __osPfsRWInode(pfs, &backupInode, PFS_WRITE, oldBank);
                    if (result != 0) {
                        return result;
                    }
                }
                for (index = 0; index < PFS_INODE_SIZE_PER_PAGE; index++) {
                    backupInode.inode_page[index].ipage = inode.inode_page[index].ipage;
                }
                oldLastPage = lastPage;
                oldBank = bank;
                firstAllocation++;
                if (pages > allocated) {
                    pages -= allocated;
                } else {
                    pages = 0;
                    break;
                }
            }
        }
        if (pages > 0 || startPage == -1) {
            return PFS_ERR_INCONSISTENT;
        }
        backupInode.inode_page[oldLastPage].inode_t.bank = bank;
        backupInode.inode_page[oldLastPage].inode_t.page = startPage;
        result = __osPfsRWInode(pfs, &backupInode, PFS_WRITE, oldBank);
        if (result != 0) {
            return result;
        }
        directory.start_page = firstPage;
        directory.company_code = companyCode;
        directory.game_code = gameCode;
        directory.data_sum = 0;
        for (index = 0; index < (s32)sizeof(directory.game_name); index++) {
            directory.game_name[index] = *gameName++;
        }
        for (index = 0; index < (s32)sizeof(directory.ext_name); index++) {
            directory.ext_name[index] = *extensionName++;
        }
        result = __osContRamWrite(
            pfs->queue, pfs->channel, pfs->dir_table + *fileNumber, (u8 *)&directory, 0);
        if (result != 0) {
            return result;
        }
        return result;
    } else {
        return PFS_ERR_INVALID;
    }
}
