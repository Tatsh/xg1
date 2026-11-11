#include "n64/libultra/include/pfsnumfiles.h"

s32 osPfsNumFiles(OSPfs *pfs, s32 *maximumFiles, s32 *usedFiles) {
    s32 index;
    s32 result;
    __OSDir directory;
    s32 count = 0;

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
    for (index = 0; index < pfs->dir_size; index++) {
        result =
            __osContRamRead(pfs->queue, pfs->channel, pfs->dir_table + index, (u8 *)&directory);
        if (result != 0) {
            return result;
        }
        if (directory.company_code != 0 && directory.game_code != 0) {
            count++;
        }
    }
    *usedFiles = count;
    *maximumFiles = pfs->dir_size;
    return 0;
}
