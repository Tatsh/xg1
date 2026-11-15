#include "n64/cartridgemonitor.h"

enum {
    GENERAL_EXCEPTION_VECTOR_ADDRESS = 0x80000180,
    TLB_EXCEPTION_VECTOR_ADDRESS = 0x80000000,
    MONITOR_EXCEPTION_FILTER_MASK = -0x802
};

void InstallCartridgeMonitorExceptionVectors(void) {
    volatile u32 *generalVector = (volatile u32 *)GENERAL_EXCEPTION_VECTOR_ADDRESS;
    volatile u32 *tlbVector = (volatile u32 *)TLB_EXCEPTION_VECTOR_ADDRESS;
    s32 i;

    for (i = 0; i < CARTRIDGE_MONITOR_VECTOR_TEMPLATE_WORD_COUNT; i++) {
        g_awOriginalGeneralExceptionVectorWords[i] = generalVector[i];
        generalVector[i] = g_awGeneralExceptionMonitorVectorTemplate[i];
    }
    for (i = 0; i < CARTRIDGE_MONITOR_VECTOR_TEMPLATE_WORD_COUNT; i++) {
        g_awOriginalTlbExceptionVectorWords[i] = tlbVector[i];
        tlbVector[i] = g_awTlbExceptionMonitorVectorTemplate[i];
    }
    WritebackInvalidateMonitorDataCache();
    InvalidateMonitorInstructionCache();
    g_dwCartridgeMonitorExceptionFilter = MONITOR_EXCEPTION_FILTER_MASK;
}
