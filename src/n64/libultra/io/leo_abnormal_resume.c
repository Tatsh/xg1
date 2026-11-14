#include "n64/libultra/include/leointerrupt.h"

void __osLeoAbnormalResume(void) {
    __OSTranxInfo *info = &g_pDiskInterruptHandle->transferInfo;
    volatile u32 piStatus;

    piStatus = PI_STATUS_REG;
    while (piStatus & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
        piStatus = PI_STATUS_REG;
    }
    LEO_BM_CONTROL_REG = info->bmCtlShadow | LEO_BM_CONTROL_RESET;
    piStatus = PI_STATUS_REG;
    while (piStatus & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
        piStatus = PI_STATUS_REG;
    }
    LEO_BM_CONTROL_REG = info->bmCtlShadow;
    __osLeoResume();
    PI_STATUS_REG = LEO_PI_CLEAR_INTERRUPT;
    g_dwOsGlobalInterruptMask |= LEO_PI_INTERRUPT_MASK;
}
