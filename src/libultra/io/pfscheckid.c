#include "io.h"

s32 __osCheckId(OSPfs *pfs) {
    s32 i;
    u8 buffer[BLOCKSIZE];
    s32 result;

    if (pfs->activebank != PFS_PRIMARY_BANK) {
        pfs->activebank = PFS_PRIMARY_BANK;
        result = __osPfsSelectBank(pfs);
        if (result != 0) {
            return result;
        }
    }
    result = __osContRamRead(pfs->queue, pfs->channel, PFS_ID_BLOCK, buffer);
    if (result != 0) {
        if (result != PFS_ERR_NEW_PACK) {
            return result;
        }
        result = __osContRamRead(pfs->queue, pfs->channel, PFS_ID_BLOCK, buffer);
        if (result != 0) {
            return result;
        }
    }
    for (i = 0; i < BLOCKSIZE; i++) {
        if (pfs->id[i] != buffer[i]) {
            return PFS_ERR_NEW_PACK;
        }
    }
    return 0;
}
