#include "io.h"
#include "n64/libultra/include/pfsdeclarepage.h"
#include "n64/libultra/include/pfsdeletefile.h"

s32 osPfsReSizeFile(
    OSPfs *pfs, u16 companyCode, u32 gameCode, u8 *gameName, u8 *extensionName, s32 byteCount) {
    s32 startPage;
    s32 result = 0;
    s32 pages;
    __OSInode inode;
    __OSInode backupInode;
    __OSDir directory;
    s32 fileNumber;
    s32 currentPages;
    __OSInodeUnit previousPage;
    __OSInodeUnit nextPage;
    u16 sum = 0;
    s32 bytes;
    s32 morePages;
    u8 bank;
    s32 allocated;
    s32 firstAllocation = 0;
    s32 bankUpdates = 0;
    s32 index;
    __OSInodeUnit releasedLastPage;
    s32 lastPage;
    s32 oldLastPage = 0;
    u8 oldBank = 0;
    u8 endBank = 0;
    s32 bankChanges = 0;
    __OSInodeUnit page;
    s32 offset;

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
    result = osPfsFindFile(pfs, companyCode, gameCode, gameName, extensionName, &fileNumber);
    if (result != 0 && result != PFS_ERR_INVALID) {
        return result;
    }
    if (fileNumber == -1) {
        return PFS_ERR_INVALID;
    }
    if (pages != 0) {
        if (pfs->activebank != PFS_PRIMARY_BANK) {
            pfs->activebank = PFS_PRIMARY_BANK;
            result = __osPfsSelectBank(pfs);
            if (result != 0) {
                return result;
            }
        }
        result = __osContRamRead(
            pfs->queue, pfs->channel, pfs->dir_table + fileNumber, (u8 *)&directory);
        if (result != 0) {
            return result;
        }
        if (directory.start_page.ipage < pfs->inode_start_page) {
            return PFS_ERR_INCONSISTENT;
        }
        startPage = directory.start_page.inode_t.page;
        oldLastPage = startPage;
        currentPages = 0;
        for (bank = directory.start_page.inode_t.bank; bank < pfs->banks;) {
            result = __osPfsRWInode(pfs, &inode, PFS_READ, bank);
            if (result != 0) {
                return result;
            }
            nextPage = inode.inode_page[startPage];
            while (nextPage.ipage >= pfs->inode_start_page) {
                ++currentPages;
                oldLastPage = nextPage.inode_t.page;
                nextPage = inode.inode_page[nextPage.inode_t.page];
                if (nextPage.inode_t.bank != bank) {
                    bank = nextPage.inode_t.bank;
                    startPage = nextPage.inode_t.page;
                    oldLastPage = nextPage.inode_t.page;
                    break;
                }
            }
            if (nextPage.ipage == PFS_EOF) {
                ++currentPages;
                break;
            }
        }
        endBank = bank;
        if (bank >= pfs->banks) {
            return PFS_ERR_INCONSISTENT;
        }
        if (pages > currentPages) {
            morePages = pages - currentPages;
            result = osPfsFreeBlocks(pfs, &bytes);
            if (morePages > bytes / (PFS_ONE_PAGE * BLOCKSIZE)) {
                return PFS_DATA_FULL;
            }
            oldBank = bank;
            for (index = 0; index < PFS_INODE_SIZE_PER_PAGE; ++index) {
                backupInode.inode_page[index].ipage = inode.inode_page[index].ipage;
            }
            for (bank = 0; bank < pfs->banks; ++bank) {
                result = __osPfsRWInode(pfs, &inode, PFS_READ, bank);
                if (result != 0) {
                    return result;
                }
                result = __osPfsDeclearPage(
                    pfs, &inode, morePages, &startPage, bank, &allocated, &lastPage);
                if (result != 0) {
                    return result;
                }
                if (startPage != -1) {
                    if (firstAllocation != 0 || endBank != bank) {
                        ++bankUpdates;
                        backupInode.inode_page[oldLastPage].inode_t.bank = bank;
                        backupInode.inode_page[oldLastPage].inode_t.page = startPage;
                        result = __osPfsRWInode(pfs, &backupInode, PFS_WRITE, oldBank);
                        if (result != 0) {
                            return result;
                        }
                    }
                    for (index = 0; index < PFS_INODE_SIZE_PER_PAGE; ++index) {
                        backupInode.inode_page[index].ipage = inode.inode_page[index].ipage;
                    }
                    if (morePages > allocated) {
                        morePages -= allocated;
                    } else {
                        morePages = 0;
                        oldBank = bank;
                        break;
                    }
                    oldLastPage = lastPage;
                    oldBank = bank;
                    firstAllocation++;
                }
            }
            if (morePages > 0 || startPage == -1) {
                return PFS_ERR_INCONSISTENT;
            }
            if (bankUpdates == 0) {
                backupInode.inode_page[oldLastPage].inode_t.bank = bank;
                backupInode.inode_page[oldLastPage].inode_t.page = startPage;
            }
            result = __osPfsRWInode(pfs, &backupInode, PFS_WRITE, oldBank);
            if (result != 0) {
                return result;
            }
        } else if (pages < currentPages) {
            page = directory.start_page;
            for (bank = directory.start_page.inode_t.bank; bank < pfs->banks;) {
                result = __osPfsRWInode(pfs, &inode, PFS_READ, bank);
                if (result != 0) {
                    return result;
                }
                previousPage = page;
                nextPage = inode.inode_page[page.inode_t.page];
                --pages;
                offset = bank > PFS_PRIMARY_BANK ? PFS_BANK_START_PAGE : pfs->inode_start_page;
                if (nextPage.inode_t.page < offset && nextPage.ipage != PFS_EOF) {
                    return PFS_ERR_INCONSISTENT;
                }
                while (pages > 0 && nextPage.ipage >= pfs->inode_start_page) {
                    --pages;
                    previousPage = nextPage;
                    nextPage = inode.inode_page[nextPage.inode_t.page];
                    if (nextPage.inode_t.bank != bank) {
                        if (pages == 1) {
                            inode.inode_page[previousPage.inode_t.page].ipage = PFS_EOF;
                            result = __osPfsRWInode(pfs, &inode, PFS_WRITE, bank);
                            if (result != 0) {
                                return result;
                            }
                        }
                        bankChanges++;
                        page = nextPage;
                        bank = nextPage.inode_t.bank;
                        result = __osPfsRWInode(pfs, &inode, PFS_READ, bank);
                        if (result != 0) {
                            return result;
                        }
                        break;
                    }
                }
                if (pages == 0) {
                    break;
                }
            }
            if (bank >= pfs->banks) {
                return PFS_ERR_INCONSISTENT;
            }
            if (bankChanges == 0) {
                inode.inode_page[previousPage.inode_t.page].ipage = PFS_EOF;
            } else {
                inode.inode_page[nextPage.inode_t.page].ipage = PFS_EOF;
            }
            if (nextPage.ipage == PFS_EOF) {
                inode.inode_page[previousPage.inode_t.page].ipage = PFS_PAGE_NOT_USED;
                result = __osPfsRWInode(pfs, &inode, PFS_WRITE, bank);
                if (result != 0) {
                    return result;
                }
            } else {
                page = nextPage;
                for (bank = nextPage.inode_t.bank; bank < pfs->banks;) {
                    result = __osPfsReleasePages(pfs,
                                                 &inode,
                                                 page.inode_t.page,
                                                 &sum,
                                                 bank,
                                                 &releasedLastPage,
                                                 PFS_KEEP_FIRST_PAGE);
                    if (result != 0) {
                        return result;
                    }
                    result = __osPfsRWInode(pfs, &inode, PFS_WRITE, bank);
                    if (result != 0) {
                        return result;
                    }
                    if (releasedLastPage.ipage == PFS_EOF) {
                        break;
                    }
                    bank = releasedLastPage.inode_t.bank;
                    page = releasedLastPage;
                    result = __osPfsRWInode(pfs, &inode, PFS_READ, bank);
                    if (result != 0) {
                        return result;
                    }
                }
                if (bank >= pfs->banks) {
                    return PFS_ERR_INCONSISTENT;
                }
            }
            if (directory.data_sum > sum) {
                directory.data_sum -= sum;
            } else {
                directory.data_sum = sum - directory.data_sum;
            }
            result = __osContRamWrite(
                pfs->queue, pfs->channel, pfs->dir_table + fileNumber, (u8 *)&directory, 0);
            if (result != 0) {
                return result;
            }
        }
        return result;
    } else {
        return PFS_ERR_INVALID;
    }
}
