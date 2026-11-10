#include "pfschecker.h"

static s32 corrupted_init(OSPfs *pfs, PfsPageReferenceCache *cache);
static s32 corrupted(OSPfs *pfs, __OSInodeUnit page, PfsPageReferenceCache *cache);

s32 osPfsChecker(OSPfs *pfs) {
    s32 i;
    s32 ret;
    __OSInodeUnit page;
    __OSInode newInode;
    __OSInode inode;
    __OSDir directory;
    __OSInodeUnit starts[PFS_CHECKER_DIRECTORY_ENTRIES];
    PfsPageReferenceCache cache;
    s32 repaired = 0;
    u8 bank;
    s32 referenceDifference;
    s32 expectedReferences;
    s32 firstPage;
    u8 pageIndex;
    __OSInodeUnit nextPage;

    ret = __osCheckId(pfs);
    if (ret == PFS_ERR_NEW_PACK) {
        ret = __osGetId(pfs);
    }
    if (ret != 0) {
        return ret;
    }
    ret = corrupted_init(pfs, &cache);
    if (ret != 0) {
        return ret;
    }
    for (i = 0; i < pfs->dir_size; i++) {
        ret = __osContRamRead(pfs->queue, pfs->channel, pfs->dir_table + i, (u8 *)&directory);
        if (ret != 0) {
            return ret;
        }
        if (directory.company_code != 0 && directory.game_code != 0) {
            page = directory.start_page;
            referenceDifference = 0;
            expectedReferences = 0;
            bank = PFS_CHECKER_INVALID_BANK;
            while (page.ipage >= pfs->inode_start_page && page.inode_t.bank < pfs->banks &&
                   page.inode_t.page > 0 && page.inode_t.page < PFS_INODE_SIZE_PER_PAGE) {
                if (bank != page.inode_t.bank) {
                    bank = page.inode_t.bank;
                    ret = __osPfsRWInode(pfs, &inode, PFS_READ, bank);
                    if (ret != 0 && ret != PFS_ERR_INCONSISTENT) {
                        return ret;
                    }
                }
                referenceDifference = corrupted(pfs, page, &cache) - expectedReferences;
                if (referenceDifference != 0) {
                    break;
                }
                expectedReferences = 1;
                page = inode.inode_page[page.inode_t.page];
            }
            if (referenceDifference != 0 || page.ipage != PFS_EOF) {
                directory.company_code = 0;
                directory.game_code = 0;
                directory.start_page.ipage = 0;
                directory.status = 0;
                directory.data_sum = 0;
                if (pfs->activebank != PFS_PRIMARY_BANK) {
                    pfs->activebank = PFS_PRIMARY_BANK;
                    ret = __osPfsSelectBank(pfs);
                    if (ret != 0) {
                        return ret;
                    }
                }
                ret = __osContRamWrite(
                    pfs->queue, pfs->channel, pfs->dir_table + i, (u8 *)&directory, 0);
                if (ret != 0) {
                    return ret;
                }
                repaired++;
            }
        } else if (directory.company_code != 0 || directory.game_code != 0) {
            directory.company_code = 0;
            directory.game_code = 0;
            directory.start_page.ipage = 0;
            directory.status = 0;
            directory.data_sum = 0;
            if (pfs->activebank != PFS_PRIMARY_BANK) {
                pfs->activebank = PFS_PRIMARY_BANK;
                ret = __osPfsSelectBank(pfs);
                if (ret != 0) {
                    return ret;
                }
            }
            ret =
                __osContRamWrite(pfs->queue, pfs->channel, pfs->dir_table + i, (u8 *)&directory, 0);
            if (ret != 0) {
                return ret;
            }
            repaired++;
        }
    }
    for (i = 0; i < pfs->dir_size; i++) {
        ret = __osContRamRead(pfs->queue, pfs->channel, pfs->dir_table + i, (u8 *)&directory);
        if (ret != 0) {
            return ret;
        }
        if (directory.company_code != 0 && directory.game_code != 0 &&
            directory.start_page.ipage >= (u16)pfs->inode_start_page) {
            starts[i].ipage = directory.start_page.ipage;
        } else {
            starts[i].ipage = 0;
        }
    }
    for (bank = 0; bank < pfs->banks; bank++) {
        ret = __osPfsRWInode(pfs, &inode, PFS_READ, bank);
        if (ret != 0 && ret != PFS_ERR_INCONSISTENT) {
            return ret;
        }
        firstPage = bank > 0 ? PFS_BANK_START_PAGE : pfs->inode_start_page;
        for (i = 0; i < firstPage; i++) {
            newInode.inode_page[i].ipage = inode.inode_page[i].ipage;
        }
        for (; i < PFS_INODE_SIZE_PER_PAGE; i++) {
            newInode.inode_page[i].ipage = PFS_PAGE_NOT_USED;
        }
        for (i = 0; i < pfs->dir_size; i++) {
            if (starts[i].inode_t.bank == bank && starts[i].ipage >= (u16)pfs->inode_start_page) {
                do {
                    pageIndex = starts[i].inode_t.page;
                    nextPage = inode.inode_page[pageIndex];
                    newInode.inode_page[pageIndex] = nextPage;
                    starts[i] = nextPage;
                } while (starts[i].inode_t.bank == bank &&
                         starts[i].ipage >= (u16)pfs->inode_start_page);
            }
        }
        ret = __osPfsRWInode(pfs, &newInode, PFS_WRITE, bank);
        if (ret != 0) {
            return ret;
        }
    }
    if (repaired != 0) {
        pfs->status |= PFS_CHECKER_REPAIRED;
    } else {
        pfs->status &= ~PFS_CHECKER_REPAIRED;
    }
    return 0;
}

static s32 corrupted_init(OSPfs *pfs, PfsPageReferenceCache *cache) {
    s32 i;
    s32 n;
    s32 offset;
    u8 bank;
    __OSInodeUnit page;
    __OSInode inode;
    s32 ret;

    for (i = 0; i < PFS_CHECKER_REFERENCE_BUCKETS; i++) {
        cache->bankMask[i] = 0;
    }
    cache->bank = PFS_CHECKER_INVALID_BANK;
    for (bank = 0; bank < pfs->banks; bank++) {
        offset = bank > 0 ? PFS_BANK_START_PAGE : pfs->inode_start_page;
        ret = __osPfsRWInode(pfs, &inode, PFS_READ, bank);
        if (ret != 0 && ret != PFS_ERR_INCONSISTENT) {
            return ret;
        }
        for (i = offset; i < PFS_INODE_SIZE_PER_PAGE; i++) {
            page = inode.inode_page[i];
            if (page.ipage >= pfs->inode_start_page && page.inode_t.bank != bank) {
                n = page.inode_t.page / PFS_CHECKER_PAGES_PER_BUCKET +
                    (page.inode_t.bank % PFS_CHECKER_BANKS_PER_MASK) * BLOCKSIZE;
                cache->bankMask[n] |= 1 << (bank % PFS_CHECKER_BANKS_PER_MASK);
            }
        }
    }
    return 0;
}

static s32 corrupted(OSPfs *pfs, __OSInodeUnit page, PfsPageReferenceCache *cache) {
    s32 j;
    s32 n;
    s32 hit = 0;
    u8 bank;
    s32 offset;
    s32 ret = 0;

    n = page.inode_t.page / PFS_CHECKER_PAGES_PER_BUCKET +
        (page.inode_t.bank % PFS_CHECKER_BANKS_PER_MASK) * BLOCKSIZE;
    for (bank = 0; bank < pfs->banks; bank++) {
        offset = bank > 0 ? PFS_BANK_START_PAGE : pfs->inode_start_page;
        if (bank == page.inode_t.bank ||
            (cache->bankMask[n] & (1 << (bank % PFS_CHECKER_BANKS_PER_MASK)))) {
            if (bank != cache->bank) {
                ret = __osPfsRWInode(pfs, &cache->inode, PFS_READ, bank);
                if (ret != 0 && ret != PFS_ERR_INCONSISTENT) {
                    return ret;
                }
                cache->bank = bank;
            }
            for (j = offset; hit < PFS_CHECKER_REFERENCE_LIMIT && j < PFS_INODE_SIZE_PER_PAGE;
                 j++) {
                if (cache->inode.inode_page[j].ipage == page.ipage) {
                    hit++;
                }
            }
            if (hit >= PFS_CHECKER_REFERENCE_LIMIT) {
                return PFS_ERR_NEW_PACK;
            }
        }
    }
    return hit;
}
