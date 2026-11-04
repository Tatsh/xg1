#include "io.h"

s32 FillControllerPakPage(OSPfs *pfs, s32 page, u8 *buffer, u8 bank) {
    s32 block;
    s32 result = 0;

    pfs->activebank = bank;
    result = __osPfsSelectBank(pfs);
    if (result != 0) {
        return result;
    }
    for (block = 0; block < PFS_ONE_PAGE; block++) {
        result =
            __osContRamWrite(pfs->queue, pfs->channel, (u32)page * PFS_ONE_PAGE + block, buffer, 0);
        if (result != 0) {
            break;
        }
    }
    pfs->activebank = PFS_PRIMARY_BANK;
    result = __osPfsSelectBank(pfs);
    return result;
}
