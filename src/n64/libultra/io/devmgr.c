#include "n64/libultra/include/devmgr.h"

#include <stddef.h>

#include "n64/libultra/include/leointerrupt.h"

void __osDevMgrMain(void *argument) {
    OSIoMesg *message;
    OSMesg event;
    OSMesg token;
    s32 result;
    OSDevMgr *manager;
    s32 notifySecondBlock;

    notifySecondBlock = 0;
    message = NULL;
    result = 0;
    manager = (OSDevMgr *)argument;
    for (;;) {
        osRecvMesg(manager->commandQueue, (OSMesg *)&message, OS_MESG_BLOCK);
        if (message->piHandle != NULL && message->piHandle->type == DEVICE_TYPE_64DD &&
            (message->piHandle->transferInfo.cmdType == OS_READ ||
             message->piHandle->transferInfo.cmdType == OS_WRITE)) {
            __OSBlockInfo *block;
            __OSTranxInfo *info;

            info = &message->piHandle->transferInfo;
            block = &info->block[info->blockNum];
            info->sectorNum = LEO_SECTOR_BEFORE_FIRST;
            if (info->transferMode != LEO_TRANSFER_SECTOR) {
                block->dramAddr = (void *)((u32)block->dramAddr - block->sectorSize);
            }
            if (info->transferMode == LEO_TRANSFER_TRACK &&
                message->piHandle->transferInfo.cmdType == OS_READ) {
                notifySecondBlock = 1;
            } else {
                notifySecondBlock = 0;
            }
            osRecvMesg(manager->accessQueue, &token, OS_MESG_BLOCK);
            __osResetGlobalIntMask(LEO_PI_INTERRUPT_MASK);
            osEPiRawWriteIo(message->piHandle,
                            LEO_BM_CONTROL_ADDRESS,
                            info->bmCtlShadow | LEO_BM_CONTROL_START);
            for (;;) {
                osRecvMesg(manager->eventQueue, &event, OS_MESG_BLOCK);
                info = &message->piHandle->transferInfo;
                block = &info->block[info->blockNum];
                if (block->errStatus == LEO_TRANSFER_DMA_BUSY) {
                    u32 status;

                    osEPiRawWriteIo(message->piHandle,
                                    LEO_BM_CONTROL_ADDRESS,
                                    info->bmCtlShadow | LEO_BM_CONTROL_RESET);
                    osEPiRawWriteIo(message->piHandle, LEO_BM_CONTROL_ADDRESS, info->bmCtlShadow);
                    osEPiRawReadIo(message->piHandle, LEO_STATUS_ADDRESS, &status);
                    if (status & LEO_STATUS_MECHANICAL_INTERRUPT) {
                        osEPiRawWriteIo(message->piHandle,
                                        LEO_BM_CONTROL_ADDRESS,
                                        info->bmCtlShadow |
                                            LEO_BM_CONTROL_CLEAR_MECHANICAL_INTERRUPT);
                    }
                    block->errStatus = LEO_TRANSFER_COMMAND_ERROR;
                    PI_STATUS_REG = LEO_PI_CLEAR_INTERRUPT;
                    __osSetGlobalIntMask(LEO_PI_INTERRUPT_MASK | LEO_CART_INTERRUPT_MASK);
                }
                osSendMesg(message->header.returnQueue, message, OS_MESG_NOBLOCK);
                if (notifySecondBlock == 1 &&
                    message->piHandle->transferInfo.block[0].errStatus == 0) {
                    notifySecondBlock = 0;
                } else {
                    break;
                }
            }
            osSendMesg(manager->accessQueue, NULL, OS_MESG_NOBLOCK);
            if (message->piHandle->transferInfo.blockNum == 1) {
                osYieldThread();
            }
        } else {
            switch (message->header.type) {
            case OS_MESG_TYPE_DMAREAD:
                osRecvMesg(manager->accessQueue, &token, OS_MESG_BLOCK);
                result = manager->dma(
                    OS_READ, message->deviceAddress, message->dramAddress, message->size);
                break;
            case OS_MESG_TYPE_DMAWRITE:
                osRecvMesg(manager->accessQueue, &token, OS_MESG_BLOCK);
                result = manager->dma(
                    OS_WRITE, message->deviceAddress, message->dramAddress, message->size);
                break;
            case OS_MESG_TYPE_EDMAREAD:
                osRecvMesg(manager->accessQueue, &token, OS_MESG_BLOCK);
                result = manager->extendedDma(message->piHandle,
                                              OS_READ,
                                              message->deviceAddress,
                                              message->dramAddress,
                                              message->size);
                break;
            case OS_MESG_TYPE_EDMAWRITE:
                osRecvMesg(manager->accessQueue, &token, OS_MESG_BLOCK);
                result = manager->extendedDma(message->piHandle,
                                              OS_WRITE,
                                              message->deviceAddress,
                                              message->dramAddress,
                                              message->size);
                break;
            case OS_MESG_TYPE_LOOPBACK:
                osSendMesg(message->header.returnQueue, message, OS_MESG_NOBLOCK);
                result = -1;
                break;
            default:
                result = -1;
                break;
            }
            if (result == 0) {
                osRecvMesg(manager->eventQueue, &event, OS_MESG_BLOCK);
                osSendMesg(message->header.returnQueue, message, OS_MESG_NOBLOCK);
                osSendMesg(manager->accessQueue, NULL, OS_MESG_NOBLOCK);
            }
        }
    }
}
