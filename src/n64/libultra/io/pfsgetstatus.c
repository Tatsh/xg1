#include "n64/libultra/include/io.h"
#include "n64/libultra/include/motor.h"
#include "n64/libultra/include/pfsidentify.h"

/** Controller Pak status bits returned by the PIF status request. */
enum {
    PFS_STATUS_CARD_REMOVED = 2,     /*!< Pak insertion or removal is in progress. */
    PFS_STATUS_ADDRESS_CRC_ERROR = 4 /*!< Accessory-address CRC error. */
};

s32 __osPfsGetStatus(OSMesgQueue *queue, s32 channel) {
    s32 result = 0;
    OSMesg message;
    u8 presentMask;
    OSContStatus status[MAXCONTROLLERS];

    __osPfsRequestData(CONT_CMD_REQUEST_STATUS);
    result = __osSiRawStartDma(OS_WRITE, &g_adOsPfsPifRam);
    osRecvMesg(queue, &message, OS_MESG_BLOCK);
    result = __osSiRawStartDma(OS_READ, &g_adOsPfsPifRam);
    osRecvMesg(queue, &message, OS_MESG_BLOCK);
    __osPfsGetInitData(&presentMask, status);

    if ((status[channel].status & CONT_CARD_ON) &&
        (status[channel].status & PFS_STATUS_CARD_REMOVED)) {
        return PFS_ERR_NEW_PACK;
    }
    if (status[channel].error != 0 || !(status[channel].status & CONT_CARD_ON)) {
        return PFS_ERR_NOPACK;
    }
    if (status[channel].status & PFS_STATUS_ADDRESS_CRC_ERROR) {
        return PFS_ERR_CONTRFAIL;
    }
    return result;
}
