#include "io.h"
#include "memory.h"

OSPiHandle g_piCartridgeHandle;

OSPiHandle *osCartRomInit(void) {
    u32 header = 0;
    u32 interruptMask;

    if (g_piCartridgeHandle.baseAddress == (K1BASE | PI_DOM1_ADDR2)) {
        return &g_piCartridgeHandle;
    }
    g_piCartridgeHandle.type = DEVICE_TYPE_CART;
    g_piCartridgeHandle.baseAddress = K1BASE | PI_DOM1_ADDR2;
    osPiRawReadIo(0, &header);
    g_piCartridgeHandle.latency = header & PI_ROM_LATENCY_MASK;
    g_piCartridgeHandle.pulse = (header >> PI_ROM_PULSE_SHIFT) & PI_ROM_PULSE_MASK;
    g_piCartridgeHandle.pageSize = (header >> PI_ROM_PAGE_SIZE_SHIFT) & PI_ROM_PAGE_SIZE_MASK;
    g_piCartridgeHandle.relDuration = (header >> PI_ROM_RELEASE_SHIFT) & PI_ROM_RELEASE_MASK;
    g_piCartridgeHandle.domain = PI_DOMAIN1;
    bzero(&g_piCartridgeHandle.transferInfo, sizeof(g_piCartridgeHandle.transferInfo));
    interruptMask = __osDisableInt();
    g_piCartridgeHandle.next = g_pRegisteredPiHandleList;
    g_pRegisteredPiHandleList = &g_piCartridgeHandle;
    __osRestoreInt(interruptMask);
    return &g_piCartridgeHandle;
}
