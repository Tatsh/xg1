#include "n64/libultra/include/pfsrepairpackid.h"

#define ERRCK(operation)                                                                           \
    if ((ret = (operation)) != 0) {                                                                \
        return ret;                                                                                \
    }

s32 __osRepairPackId(OSPfs *pfs, __OSPackId *badid, __OSPackId *newid) {
    s32 ret = 0;
    u8 temp[BLOCKSIZE];
    u8 comp[BLOCKSIZE];
    u8 mask = 0;
    int i;
    int j;
    u16 index[PFS_ID_COPIES];

    if (pfs->activebank != PFS_PRIMARY_BANK) {
        pfs->activebank = PFS_PRIMARY_BANK;
        ERRCK(__osPfsSelectBank(pfs));
    }
    newid->repaired = -1;
    newid->random = osGetCount();
    newid->serial_mid = badid->serial_mid;
    newid->serial_low = badid->serial_low;

    for (j = 0; j < PFS_MAX_BANKS;) {
        pfs->activebank = j;
        ERRCK(__osPfsSelectBank(pfs));
        ERRCK(__osContRamRead(pfs->queue, pfs->channel, PFS_BANK_PROBE_BLOCK, temp));
        temp[0] = j | PFS_BANK_PROBE_MARKER;
        for (i = 1; i < BLOCKSIZE; i++) {
            temp[i] = ~temp[i];
        }
        ERRCK(__osContRamWrite(pfs->queue, pfs->channel, PFS_BANK_PROBE_BLOCK, temp, 0));
        ERRCK(__osContRamRead(pfs->queue, pfs->channel, PFS_BANK_PROBE_BLOCK, comp));
        for (i = 0; i < BLOCKSIZE; i++) {
            if (comp[i] != temp[i]) {
                break;
            }
        }
        if (i != BLOCKSIZE) {
            break;
        }
        if (j > 0) {
            pfs->activebank = PFS_PRIMARY_BANK;
            ERRCK(__osPfsSelectBank(pfs));
            ERRCK(__osContRamRead(pfs->queue, pfs->channel, PFS_BANK_PROBE_BLOCK, temp));
            if (temp[0] != PFS_BANK_PROBE_MARKER) {
                break;
            }
        }
        j++;
    }

    pfs->activebank = PFS_PRIMARY_BANK;
    ERRCK(__osPfsSelectBank(pfs));
    mask = (j > 0) ? PFS_DEVICE_MEMORY : 0;
    newid->deviceid = (badid->deviceid & PFS_DEVICE_OTHER_BITS) | mask;
    newid->banks = j;
    newid->version = badid->version;
    __osIdCheckSum((u16 *)newid, &newid->checksum, &newid->inverted_checksum);

    index[0] = PFS_ID_0AREA;
    index[1] = PFS_ID_1AREA;
    index[2] = PFS_ID_2AREA;
    index[3] = PFS_ID_3AREA;
    for (i = 0; i < PFS_ID_COPIES; i++) {
        ERRCK(
            __osContRamWrite(pfs->queue, pfs->channel, index[i], (u8 *)newid, PFS_ID_WRITE_FORCE));
    }
    ERRCK(__osContRamRead(pfs->queue, pfs->channel, PFS_ID_0AREA, temp));
    for (i = 0; i < BLOCKSIZE; i++) {
        if (temp[i] != ((u8 *)newid)[i]) {
            return PFS_ERR_ID_FATAL;
        }
    }
    return 0;
}
