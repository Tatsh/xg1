#include "n64/libultra/include/pfsreadwritefile.h"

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

s32 osPfsReadWriteFile(
    OSPfs *pfs, s32 fileNumber, u8 flag, s32 offset, s32 sizeInBytes, u8 *dataBuffer) {
    s32 result;
    __OSDir directory;
    __OSInode inode;
    __OSInodeUnit currentPage;
    s32 currentBlock;
    s32 remainingBlocks;
    u8 *buffer;
    u8 bank;
    u16 blockNumber;

    if (fileNumber >= pfs->dir_size || fileNumber < 0) {
        return PFS_ERR_INVALID;
    }
    if (sizeInBytes <= 0 || sizeInBytes % BLOCKSIZE != 0) {
        return PFS_ERR_INVALID;
    }
    if (offset < 0 || offset % BLOCKSIZE != 0) {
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
    if (!(directory.start_page.ipage >= pfs->inode_start_page &&
          directory.start_page.inode_t.bank < pfs->banks && directory.start_page.inode_t.page > 0 &&
          directory.start_page.inode_t.page < PFS_INODE_SIZE_PER_PAGE)) {
        if (directory.start_page.ipage == PFS_EOF) {
            return PFS_ERR_INVALID;
        }
        return PFS_ERR_INCONSISTENT;
    }
    if (flag == PFS_READ && !(directory.status & DIR_STATUS_OCCUPIED)) {
        return PFS_ERR_BAD_DATA;
    }
    bank = PFS_FILE_UNCACHED_BANK;
    currentBlock = offset / BLOCKSIZE;
    currentPage = directory.start_page;
    while (currentBlock >= PFS_ONE_PAGE) {
        result = __osPfsGetNextPage(pfs, &bank, &inode, &currentPage);
        if (result != 0) {
            return result;
        }
        currentBlock -= PFS_ONE_PAGE;
    }
    remainingBlocks = sizeInBytes / BLOCKSIZE;
    buffer = dataBuffer;
    while (remainingBlocks > 0) {
        if (currentBlock == PFS_ONE_PAGE) {
            result = __osPfsGetNextPage(pfs, &bank, &inode, &currentPage);
            if (result != 0) {
                return result;
            }
            currentBlock = 0;
        }
        if (pfs->activebank != currentPage.inode_t.bank) {
            pfs->activebank = currentPage.inode_t.bank;
            result = __osPfsSelectBank(pfs);
            if (result != 0) {
                return result;
            }
        }
        blockNumber = currentPage.inode_t.page * PFS_ONE_PAGE + currentBlock;
        if (flag == PFS_READ) {
            result = __osContRamRead(pfs->queue, pfs->channel, blockNumber, buffer);
        } else {
            result = __osContRamWrite(pfs->queue, pfs->channel, blockNumber, buffer, 0);
        }
        if (result != 0) {
            return result;
        }
        buffer += BLOCKSIZE;
        currentBlock++;
        remainingBlocks--;
    }
    if (flag == PFS_WRITE && !(directory.status & DIR_STATUS_OCCUPIED)) {
        directory.status |= DIR_STATUS_OCCUPIED;
        pfs->activebank = PFS_PRIMARY_BANK;
        result = __osPfsSelectBank(pfs);
        if (result != 0) {
            return result;
        }
        result = __osContRamWrite(
            pfs->queue, pfs->channel, pfs->dir_table + fileNumber, (u8 *)&directory, 0);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}
