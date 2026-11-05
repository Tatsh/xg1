#include "io.h"

s32 __osBlockSum(OSPfs *pfs, u8 page, u16 *sum, u8 bank) {
    s32 i;
    s32 result = 0;
    u8 buffer[BLOCKSIZE];

    pfs->activebank = bank;
    result = __osPfsSelectBank(pfs);
    if (result != 0) {
        return result;
    }
    for (i = 0; i < PFS_ONE_PAGE; i++) {
        result = __osContRamRead(pfs->queue, pfs->channel, page * PFS_ONE_PAGE + i, buffer);
        if (result != 0) {
            pfs->activebank = PFS_PRIMARY_BANK;
            __osPfsSelectBank(pfs);
            return result;
        }
        *sum = (u16)(*sum + __osSumcalc(buffer, BLOCKSIZE));
    }
    pfs->activebank = PFS_PRIMARY_BANK;
    result = __osPfsSelectBank(pfs);
    return result;
}
