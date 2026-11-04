#include "io.h"

s32 __osPfsSelectBank(OSPfs *pfs) {
    u8 buffer[BLOCKSIZE];
    s32 i;
    s32 result = 0;

    for (i = 0; i < BLOCKSIZE; i++) {
        buffer[i] = pfs->activebank;
    }
    result = __osContRamWrite(pfs->queue, pfs->channel, PFS_BANK_SELECT_BLOCK, buffer, 0);
    return result;
}
