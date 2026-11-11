#include "n64/libultra/include/motor.h"
#include "n64/libultra/include/pfsidentify.h"

enum { MOTOR_ON_RESPONSE_CRC = 0xeb };

s32 osMotorStart(OSPfs *pfs) {
    s32 index;
    s32 result;
    u8 *response = (u8 *)&g_adOsPfsPifRam;
    __OSContRamReadFormat format;

    __osSiGetAccess();
    g_bOsControllerLastCommand = CONT_CMD_WRITE_MEMPACK;
    __osSiRawStartDma(OS_WRITE, &g_adRumbleMotorOnPifPackets[pfs->channel]);
    osRecvMesg(pfs->queue, 0, OS_MESG_BLOCK);
    result = __osSiRawStartDma(OS_READ, &g_adOsPfsPifRam);
    osRecvMesg(pfs->queue, 0, OS_MESG_BLOCK);

    response = (u8 *)&g_adOsPfsPifRam;
    if (pfs->channel != 0) {
        for (index = 0; index < pfs->channel; index++) {
            response++;
        }
    }
    format = *(__OSContRamReadFormat *)response;
    result = CHNL_ERR(format);
    if (result == 0 && format.datacrc != MOTOR_ON_RESPONSE_CRC) {
        result = PFS_ERR_CONTRFAIL;
    }
    __osSiRelAccess();
    return result;
}
