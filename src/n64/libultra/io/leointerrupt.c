#include "leointerrupt.h"

s32 __osLeoInterrupt(void) {
    u32 status = 0;
    volatile u32 piStatus;
    u32 bmStatus;
    __OSTranxInfo *info;
    __OSBlockInfo *block;
    s32 index;
    __OSBlockInfo *firstBlock;

    info = &g_pDiskInterruptHandle->transferInfo;
    block = &info->block[info->blockNum];
    piStatus = PI_STATUS_REG;
    if (piStatus & PI_STATUS_DMA_BUSY) {
        g_dwOsGlobalInterruptMask &= ~LEO_CART_INTERRUPT_MASK;
        block->errStatus = LEO_TRANSFER_DMA_BUSY;
        __osLeoResume();
        return 1;
    }
    piStatus = PI_STATUS_REG;
    while (piStatus & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
        piStatus = PI_STATUS_REG;
    }
    status = LEO_STATUS_REG;
    if (status & LEO_STATUS_MECHANICAL_INTERRUPT) {
        piStatus = PI_STATUS_REG;
        while (piStatus & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
            piStatus = PI_STATUS_REG;
        }
        LEO_BM_CONTROL_REG = info->bmCtlShadow | LEO_BM_CONTROL_CLEAR_MECHANICAL_INTERRUPT;
        block->errStatus = 0;
        return 0;
    }
    if (info->cmdType == LEO_COMMAND_COMPLETE) {
        return 1;
    }
    if (status & LEO_STATUS_BM_ERROR) {
        piStatus = PI_STATUS_REG;
        while (piStatus & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
            piStatus = PI_STATUS_REG;
        }
        status = LEO_STATUS_REG;
        block->errStatus = LEO_TRANSFER_BM_ERROR;
        __osLeoResume();
        PI_STATUS_REG = LEO_PI_CLEAR_INTERRUPT;
        g_dwOsGlobalInterruptMask |= LEO_PI_INTERRUPT_MASK;
        return 1;
    }
    if (info->cmdType == OS_WRITE) {
        if (!(status & LEO_STATUS_DATA_REQUEST)) {
            if (info->sectorNum + 1 != info->transferMode * LEO_DATA_SECTORS_PER_BLOCK) {
                block->errStatus = LEO_TRANSFER_SECTOR_ERROR;
                __osLeoAbnormalResume();
                return 1;
            }
            PI_STATUS_REG = LEO_PI_CLEAR_INTERRUPT;
            g_dwOsGlobalInterruptMask |= LEO_PI_INTERRUPT_MASK;
            block->errStatus = 0;
            __osLeoResume();
            return 1;
        }
        block->dramAddr = (u8 *)block->dramAddr + block->sectorSize;
        info->sectorNum++;
        osEPiRawStartDma(g_pDiskInterruptHandle,
                         OS_WRITE,
                         LEO_SECTOR_BUFFER_ADDRESS,
                         block->dramAddr,
                         block->sectorSize);
        return 1;
    }
    if (info->cmdType == OS_READ) {
        if (info->transferMode == LEO_TRANSFER_SECTOR) {
            if ((s32)(block->C1ErrNum + LEO_SECTOR_C1_WINDOW) < info->sectorNum) {
                block->errStatus = 0;
                __osLeoAbnormalResume();
                return 1;
            }
            if (!(status & LEO_STATUS_DATA_REQUEST)) {
                block->errStatus = LEO_TRANSFER_C1_ERROR;
                __osLeoAbnormalResume();
                return 1;
            }
        } else {
            block->dramAddr = (u8 *)block->dramAddr + block->sectorSize;
        }
        bmStatus = LEO_BM_STATUS_REG;
        if (((bmStatus & LEO_BM_STATUS_C1_SINGLE) && (bmStatus & LEO_BM_STATUS_C1_DOUBLE)) ||
            (bmStatus & LEO_BM_STATUS_RECORD_C1)) {
            if (block->C1ErrNum >= LEO_C1_SECTOR_CAPACITY) {
                if (info->transferMode != LEO_TRANSFER_SECTOR ||
                    info->sectorNum >= LEO_C1_STRICT_SECTOR) {
                    block->errStatus = LEO_TRANSFER_C1_ERROR;
                    __osLeoAbnormalResume();
                    return 1;
                }
            } else {
                index = block->C1ErrNum;
                block->C1ErrSector[index] = info->sectorNum + 1;
            }
            block->C1ErrNum++;
        }
        if (status & LEO_STATUS_C2_TRANSFER) {
            if (info->sectorNum != LEO_C2_REQUEST_SECTOR) {
                block->errStatus = LEO_TRANSFER_SECTOR_ERROR;
                __osLeoAbnormalResume();
            }
            if (info->transferMode == LEO_TRANSFER_TRACK && info->blockNum == 0) {
                info->blockNum = 1;
                info->sectorNum = LEO_SECTOR_BEFORE_FIRST;
                info->block[1].dramAddr = (u8 *)info->block[1].dramAddr - info->block[1].sectorSize;
                block->errStatus = LEO_TRANSFER_BM_ERROR;
            } else {
                PI_STATUS_REG = LEO_PI_CLEAR_INTERRUPT;
                g_dwOsGlobalInterruptMask |= LEO_PI_INTERRUPT_MASK;
                info->cmdType = LEO_COMMAND_COMPLETE;
                block->errStatus = 0;
            }
            osEPiRawStartDma(g_pDiskInterruptHandle,
                             OS_READ,
                             LEO_C2_BUFFER_ADDRESS,
                             block->C2Addr,
                             block->sectorSize * LEO_C2_SECTOR_COUNT);
            return 1;
        }
        if (info->sectorNum == LEO_SECTOR_BEFORE_FIRST &&
            info->transferMode == LEO_TRANSFER_TRACK && info->blockNum == 1) {
            firstBlock = &info->block[0];
            if (firstBlock->C1ErrNum == 0) {
                if (((u32 *)firstBlock->C2Addr)[0] | ((u32 *)firstBlock->C2Addr)[1] |
                    ((u32 *)firstBlock->C2Addr)[2] | ((u32 *)firstBlock->C2Addr)[3]) {
                    firstBlock->errStatus = LEO_TRANSFER_SECTOR_ERROR;
                    __osLeoAbnormalResume();
                    return 1;
                }
            }
            firstBlock->errStatus = 0;
            __osLeoResume();
        }
        info->sectorNum++;
        if (status & LEO_STATUS_DATA_REQUEST) {
            if (info->sectorNum >= LEO_DATA_SECTORS_PER_BLOCK) {
                block->errStatus = LEO_TRANSFER_SECTOR_ERROR;
                __osLeoAbnormalResume();
                return 1;
            }
            osEPiRawStartDma(g_pDiskInterruptHandle,
                             OS_READ,
                             LEO_SECTOR_BUFFER_ADDRESS,
                             block->dramAddr,
                             block->sectorSize);
            block->errStatus = 0;
            return 1;
        }
        if (info->sectorNum < LEO_DATA_SECTORS_PER_BLOCK) {
            block->errStatus = LEO_TRANSFER_SECTOR_ERROR;
            __osLeoAbnormalResume();
            return 1;
        }
        return 1;
    }
    block->errStatus = LEO_TRANSFER_INVALID_COMMAND;
    __osLeoAbnormalResume();
    return 1;
}
