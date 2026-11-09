#include "n64/libultra/include/io.h"

s32 __osPfsRWInode(OSPfs *pfs, __OSInode *inode, u8 flag, u8 bank) {
    u8 sum;
    s32 j;
    s32 ret;
    s32 offset;
    u8 *addr;

    if (pfs->activebank != PFS_PRIMARY_BANK) {
        pfs->activebank = PFS_PRIMARY_BANK;
        if ((ret = __osPfsSelectBank(pfs)) != 0) {
            return ret;
        }
    }
    offset = bank > 0 ? PFS_BANK_START_PAGE : pfs->inode_start_page;
    if (flag == PFS_WRITE) {
        inode->inode_page[0].inode_t.page =
            __osSumcalc((u8 *)&inode->inode_page[offset],
                        (PFS_INODE_SIZE_PER_PAGE - offset) * (s32)sizeof(__OSInodeUnit));
    }
    for (j = 0; j < PFS_ONE_PAGE; j++) {
        addr = (u8 *)inode->inode_page + j * BLOCKSIZE;
        if (flag == PFS_WRITE) {
            ret = __osContRamWrite(
                pfs->queue, pfs->channel, pfs->inode_table + bank * PFS_ONE_PAGE + j, addr, 0);
            ret = __osContRamWrite(
                pfs->queue, pfs->channel, pfs->minode_table + bank * PFS_ONE_PAGE + j, addr, 0);
        } else {
            ret = __osContRamRead(
                pfs->queue, pfs->channel, pfs->inode_table + bank * PFS_ONE_PAGE + j, addr);
        }
        if (ret != 0) {
            return ret;
        }
    }
    if (flag == PFS_READ) {
        sum = __osSumcalc((u8 *)&inode->inode_page[offset],
                          (PFS_INODE_SIZE_PER_PAGE - offset) * (s32)sizeof(__OSInodeUnit));
        if (sum != inode->inode_page[0].inode_t.page) {
            for (j = 0; j < PFS_ONE_PAGE; j++) {
                addr = (u8 *)inode->inode_page + j * BLOCKSIZE;
                ret = __osContRamRead(
                    pfs->queue, pfs->channel, pfs->minode_table + bank * PFS_ONE_PAGE + j, addr);
            }
            if (sum != inode->inode_page[0].inode_t.page) {
                return PFS_ERR_INCONSISTENT;
            }
            for (j = 0; j < PFS_ONE_PAGE; j++) {
                addr = (u8 *)inode->inode_page + j * BLOCKSIZE;
                ret = __osContRamWrite(
                    pfs->queue, pfs->channel, pfs->inode_table + bank * PFS_ONE_PAGE + j, addr, 0);
            }
        } else {
            for (j = 0; j < PFS_ONE_PAGE; j++) {
                addr = (u8 *)inode->inode_page + j * BLOCKSIZE;
                ret = __osContRamWrite(
                    pfs->queue, pfs->channel, pfs->minode_table + bank * PFS_ONE_PAGE + j, addr, 0);
            }
        }
    }
    return 0;
}
