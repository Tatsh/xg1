#include "io.h"
#include "memory.h"

OSPiHandle g_piDiskDriveHandle;
OSPiHandle *g_pDiskInterruptHandle;

OSPiHandle *osLeoDiskInit(void) {
    u32 interruptMask;

    g_piDiskDriveHandle.type = DEVICE_TYPE_64DD;
    g_piDiskDriveHandle.baseAddress = K1BASE | PI_DOM2_ADDR1;
    g_piDiskDriveHandle.latency = LEO_PI_LATENCY;
    g_piDiskDriveHandle.pulse = LEO_PI_PULSE;
    g_piDiskDriveHandle.pageSize = LEO_PI_PAGE_SIZE;
    g_piDiskDriveHandle.relDuration = LEO_PI_RELEASE;
    g_piDiskDriveHandle.domain = PI_DOMAIN2;
    PI_BSD_DOM2_LAT_REG = LEO_PI_LATENCY;
    PI_BSD_DOM2_PWD_REG = g_piDiskDriveHandle.pulse;
    PI_BSD_DOM2_PGS_REG = g_piDiskDriveHandle.pageSize;
    PI_BSD_DOM2_RLS_REG = g_piDiskDriveHandle.relDuration;
    bzero(&g_piDiskDriveHandle.transferInfo, sizeof(g_piDiskDriveHandle.transferInfo));
    interruptMask = __osDisableInt();
    g_piDiskDriveHandle.next = g_pRegisteredPiHandleList;
    g_pRegisteredPiHandleList = &g_piDiskDriveHandle;
    g_pDiskInterruptHandle = &g_piDiskDriveHandle;
    __osRestoreInt(interruptMask);
    return &g_piDiskDriveHandle;
}
