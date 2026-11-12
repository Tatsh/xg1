#include "n64/libultra/include/devmgr.h"

/** PI command priorities and the inactive-manager status. */
enum {
    PI_DMA_HIGH_PRIORITY = 1,    /*!< Insert this request ahead of queued normal transfers. */
    PI_DMA_MANAGER_INACTIVE = -1 /*!< The PI device manager has not been started. */
};

s32 osPiStartDma(OSIoMesg *message,
                 s32 priority,
                 s32 direction,
                 u32 deviceAddress,
                 void *dramAddress,
                 u32 size,
                 OSMesgQueue *returnQueue) {
    register s32 result;
    register OSMesgQueue *commandQueue;

    if (!g_adPiDeviceManager.active) {
        return PI_DMA_MANAGER_INACTIVE;
    }
    if (direction == OS_READ) {
        message->header.type = OS_MESG_TYPE_DMAREAD;
    } else {
        message->header.type = OS_MESG_TYPE_DMAWRITE;
    }
    message->header.priority = priority;
    message->header.returnQueue = returnQueue;
    message->dramAddress = dramAddress;
    message->deviceAddress = deviceAddress;
    message->size = size;
    message->piHandle = 0;
    if (priority == PI_DMA_HIGH_PRIORITY) {
        commandQueue = osPiGetCmdQueue();
        result = osJamMesg(commandQueue, (OSMesg)message, OS_MESG_NOBLOCK);
    } else {
        commandQueue = osPiGetCmdQueue();
        result = osSendMesg(commandQueue, (OSMesg)message, OS_MESG_NOBLOCK);
    }
    return result;
}
