#include "io.h"

void __osContGetInitData(u8 *presentMask, OSContStatus *status) {
    u8 *pointer;
    __OSContRequesFormat format;
    s32 index;
    u8 present = 0;

    pointer = (u8 *)&g_adOsControllerPifRam;
    for (index = 0; index < g_bControllerChannelCount;
         index++, pointer += sizeof(__OSContRequesFormat), status++) {
        format = *(__OSContRequesFormat *)pointer;
        status->error = CHNL_ERR(format);
        if (status->error == 0) {
            status->type = (format.typeHigh << 8) | format.typeLow;
            status->status = format.status;
            present |= 1 << index;
        }
    }
    *presentMask = present;
}
