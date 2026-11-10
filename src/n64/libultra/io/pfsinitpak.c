#include "n64/libultra/include/pfschecker.h"
#include "n64/libultra/include/pfsidentify.h"

s32 osPfsInitPak(OSMesgQueue *queue, OSPfs *pfs, s32 channel) {
    s32 byte;
    s32 result = 0;
    u16 sum;
    u16 inverseSum;
    u8 temporary[BLOCKSIZE];
    __OSPackId *id;
    __OSPackId repaired;

    __osSiGetAccess();
    result = __osPfsGetStatus(queue, channel);
    __osSiRelAccess();
    if (result != 0) {
        return result;
    }
    pfs->queue = queue;
    pfs->channel = channel;
    pfs->status = 0;
    pfs->activebank = PFS_PRIMARY_BANK;
    result = __osPfsSelectBank(pfs);
    if (result != 0) {
        return result;
    }
    /* The original checks this stack buffer before reading an ID block. */
    __osIdCheckSum((u16 *)temporary, &sum, &inverseSum);
    id = (__OSPackId *)temporary;
    if (id->checksum != sum || id->inverted_checksum != inverseSum) {
        result = __osCheckPackId(pfs, id);
        if (result != 0) {
            return result;
        }
        if (result != 0) {
            return result;
        }
    }
    if (!(id->deviceid & PFS_DEVICE_MEMORY)) {
        result = __osRepairPackId(pfs, id, &repaired);
        if (result != 0) {
            return result;
        }
        id = &repaired;
        if (!(id->deviceid & PFS_DEVICE_MEMORY)) {
            return PFS_ERR_DEVICE;
        }
    }
    for (byte = 0; byte < (s32)sizeof(pfs->id); byte++) {
        pfs->id[byte] = ((u8 *)id)[byte];
    }
    pfs->version = id->version;
    pfs->banks = id->banks;
    pfs->inode_start_page =
        PFS_RESERVED_HEADER_PAGES + PFS_DIRECTORY_PAGES + PFS_INODE_TABLE_COPIES * pfs->banks;
    pfs->dir_size = PFS_DIRECTORY_PAGES * PFS_ONE_PAGE;
    pfs->inode_table = PFS_RESERVED_HEADER_PAGES * PFS_ONE_PAGE;
    pfs->minode_table = (PFS_RESERVED_HEADER_PAGES + pfs->banks) * PFS_ONE_PAGE;
    pfs->dir_table = pfs->minode_table + pfs->banks * PFS_ONE_PAGE;
    result = __osContRamRead(pfs->queue, pfs->channel, PFS_LABEL_AREA, pfs->label);
    if (result != 0) {
        return result;
    }
    result = osPfsChecker(pfs);
    pfs->status |= PFS_INITIALIZED;
    return result;
}
