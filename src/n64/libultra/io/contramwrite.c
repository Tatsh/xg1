#include "io.h"
#include "pfsidentify.h"

enum { CONT_RAM_WRITE_INITIAL_RETRY_COUNTER = 2 };

s32 __osContRamWrite(OSMesgQueue *queue, s32 channel, u16 address, u8 *buffer, s32 force) {
    s32 result = 0;
    s32 i;
    u8 *pointer = (u8 *)&g_adOsPfsPifRam;
    __OSContRamReadFormat format;
    s32 retry = CONT_RAM_WRITE_INITIAL_RETRY_COUNTER;

    if (force != PFS_ID_WRITE_FORCE && address < PFS_LABEL_AREA && address != 0) {
        return 0;
    }
    __osSiGetAccess();
    g_bOsControllerLastCommand = CONT_CMD_WRITE_MEMPACK;
    __osPackRamWriteData(channel, address, buffer);
    result = __osSiRawStartDma(OS_WRITE, &g_adOsPfsPifRam);
    osRecvMesg(queue, 0, OS_MESG_BLOCK);
    do {
        result = __osSiRawStartDma(OS_READ, &g_adOsPfsPifRam);
        osRecvMesg(queue, 0, OS_MESG_BLOCK);
        pointer = (u8 *)&g_adOsPfsPifRam;
        if (channel != 0) {
            for (i = 0; i < channel; i++) {
                pointer++;
            }
        }
        format = *(__OSContRamReadFormat *)pointer;
        result = CHNL_ERR(format);
        if (result == 0) {
            if (__osContDataCrc(buffer) != format.datacrc) {
                result = __osPfsGetStatus(queue, channel);
                if (result != 0) {
                    __osSiRelAccess();
                    return result;
                }
                result = PFS_ERR_CONTRFAIL;
            }
        } else {
            result = PFS_ERR_NOPACK;
        }
    } while (result == PFS_ERR_CONTRFAIL && retry-- >= 0);
    __osSiRelAccess();
    return result;
}
