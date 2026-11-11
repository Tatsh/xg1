#include "n64/libultra/include/pfsidentify.h"

s32 __osCheckPackId(OSPfs *pfs, __OSPackId *id) {
    u16 blocks[PFS_ID_COPIES];
    s32 result = 0;
    u16 sum;
    u16 inverseSum;
    s32 copy;
    s32 replacement;

    if (pfs->activebank != PFS_PRIMARY_BANK) {
        pfs->activebank = PFS_PRIMARY_BANK;
        result = __osPfsSelectBank(pfs);
        if (result != 0) {
            return result;
        }
    }

    blocks[0] = PFS_ID_0AREA;
    blocks[1] = PFS_ID_1AREA;
    blocks[2] = PFS_ID_2AREA;
    blocks[3] = PFS_ID_3AREA;

    for (copy = 1; copy < PFS_ID_COPIES; copy++) {
        result = __osContRamRead(pfs->queue, pfs->channel, blocks[copy], (u8 *)id);
        if (result != 0) {
            return result;
        }
        __osIdCheckSum((u16 *)id, &sum, &inverseSum);
        if (id->checksum == sum && id->inverted_checksum == inverseSum) {
            break;
        }
    }
    if (copy == PFS_ID_COPIES) {
        return PFS_ERR_ID_FATAL;
    }

    for (replacement = 0; replacement < PFS_ID_COPIES; replacement++) {
        if (replacement != copy) {
            result = __osContRamWrite(
                pfs->queue, pfs->channel, blocks[replacement], (u8 *)id, PFS_ID_WRITE_FORCE);
            if (result != 0) {
                return result;
            }
        }
    }
    return 0;
}
