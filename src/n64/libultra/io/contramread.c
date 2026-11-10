#include "io.h"
#include "pfsidentify.h"

enum { CONT_RAM_READ_INITIAL_RETRY_COUNTER = 2 };

s32 __osContRamRead(OSMesgQueue *queue, s32 channel, u16 address, u8 *buffer) {
    s32 result = 0;
    s32 i;
    u8 *pointer = (u8 *)&g_adOsPfsPifRam;
    __OSContRamReadFormat format;
    s32 retry = CONT_RAM_READ_INITIAL_RETRY_COUNTER;

    __osSiGetAccess();
    g_bOsControllerLastCommand = CONT_CMD_READ_MEMPACK;
    __osPackRamReadData(channel, address);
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
            u8 crc;

            crc = __osContDataCrc(format.data);
            if (crc != format.datacrc) {
                result = __osPfsGetStatus(queue, channel);
                if (result != 0) {
                    __osSiRelAccess();
                    return result;
                }
                result = PFS_ERR_CONTRFAIL;
            } else {
                for (i = 0; i < BLOCKSIZE; i++) {
                    *buffer++ = format.data[i];
                }
            }
        } else {
            result = PFS_ERR_NOPACK;
        }
        if (result != PFS_ERR_CONTRFAIL) {
            break;
        }
    } while (0 <= retry--);
    __osSiRelAccess();
    return result;
}
