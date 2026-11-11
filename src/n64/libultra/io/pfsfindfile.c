#include "n64/libultra/include/io.h"

s32 osPfsFindFile(
    OSPfs *pfs, u16 companyCode, u32 gameCode, u8 *gameName, u8 *extensionName, s32 *fileNumber) {
    s32 slot;
    s32 index;
    __OSDir directory;
    s32 result = 0;
    s32 mismatch;

    if (__osCheckId(pfs) == PFS_ERR_NEW_PACK) {
        return PFS_ERR_NEW_PACK;
    }
    for (slot = 0; slot < pfs->dir_size; slot++) {
        result = __osContRamRead(pfs->queue, pfs->channel, pfs->dir_table + slot, (u8 *)&directory);
        if (result != 0) {
            return result;
        }
        if (directory.company_code == companyCode && directory.game_code == gameCode) {
            mismatch = 0;
            if (gameName != 0) {
                for (index = 0; index < (s32)sizeof(directory.game_name); index++) {
                    if (directory.game_name[index] != gameName[index]) {
                        mismatch = 1;
                        break;
                    }
                }
            }
            if (extensionName != 0 && mismatch == 0) {
                for (index = 0; index < (s32)sizeof(directory.ext_name); index++) {
                    if (directory.ext_name[index] != extensionName[index]) {
                        mismatch = 1;
                        break;
                    }
                }
            }
            if (mismatch == 0) {
                *fileNumber = slot;
                return result;
            }
        }
    }
    *fileNumber = -1;
    return PFS_ERR_INVALID;
}
