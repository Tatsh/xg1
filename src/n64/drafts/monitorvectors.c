#include "n64/cartridgemonitor.h"

enum {
    GENERAL_VECTOR_TEMPLATE_ADDRESS = 0x80076188,
    GENERAL_VECTOR_BACKUP_ADDRESS = 0x8007619c,
    GENERAL_EXCEPTION_VECTOR_ADDRESS = 0x80000180,
    TLB_VECTOR_TEMPLATE_ADDRESS = 0x800761c0,
    TLB_VECTOR_BACKUP_ADDRESS = 0x800761d4,
    TLB_EXCEPTION_VECTOR_ADDRESS = 0x80000000,
    MONITOR_EXCEPTION_FILTER_ADDRESS = 0x8015ed20,
    MONITOR_EXCEPTION_FILTER_MASK = -0x802
};

void InstallCartridgeMonitorExceptionVectors(void) {
    const u32 *generalTemplate = (const u32 *)GENERAL_VECTOR_TEMPLATE_ADDRESS;
    u32 *generalBackup = (u32 *)GENERAL_VECTOR_BACKUP_ADDRESS;
    volatile u32 *generalVector = (volatile u32 *)GENERAL_EXCEPTION_VECTOR_ADDRESS;
    const u32 *tlbTemplate = (const u32 *)TLB_VECTOR_TEMPLATE_ADDRESS;
    u32 *tlbBackup = (u32 *)TLB_VECTOR_BACKUP_ADDRESS;
    volatile u32 *tlbVector = (volatile u32 *)TLB_EXCEPTION_VECTOR_ADDRESS;

    do {
        *generalBackup++ = *generalVector;
        *generalVector++ = *generalTemplate++;
    } while (generalTemplate != (const u32 *)GENERAL_VECTOR_BACKUP_ADDRESS);
    do {
        *tlbBackup++ = *tlbVector;
        *tlbVector++ = *tlbTemplate++;
    } while (tlbTemplate != (const u32 *)TLB_VECTOR_BACKUP_ADDRESS);
    WritebackInvalidateMonitorDataCache();
    InvalidateMonitorInstructionCache();
    *(volatile u32 *)MONITOR_EXCEPTION_FILTER_ADDRESS = MONITOR_EXCEPTION_FILTER_MASK;
}
