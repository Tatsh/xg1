#include "epirawdma.h"

s32 osEPiRawStartDma(
    OSPiHandle *handle, s32 direction, u32 deviceAddress, void *dramAddress, u32 size) {
    u32 status;
    u32 domain;

    status = PI_STATUS_REG;
    while (status & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
        status = PI_STATUS_REG;
    }
    domain = handle->domain;
    if (g_apPiDomainTimingCache[domain] != handle) {
        OSPiHandle *current = g_apPiDomainTimingCache[domain];

        if (domain == PI_DOMAIN1) {
            if (current->latency != handle->latency) {
                PI_BSD_DOM1_LAT_REG = handle->latency;
            }
            if (current->pageSize != handle->pageSize) {
                PI_BSD_DOM1_PGS_REG = handle->pageSize;
            }
            if (current->relDuration != handle->relDuration) {
                PI_BSD_DOM1_RLS_REG = handle->relDuration;
            }
            if (current->pulse != handle->pulse) {
                PI_BSD_DOM1_PWD_REG = handle->pulse;
            }
        } else {
            if (current->latency != handle->latency) {
                PI_BSD_DOM2_LAT_REG = handle->latency;
            }
            if (current->pageSize != handle->pageSize) {
                PI_BSD_DOM2_PGS_REG = handle->pageSize;
            }
            if (current->relDuration != handle->relDuration) {
                PI_BSD_DOM2_RLS_REG = handle->relDuration;
            }
            if (current->pulse != handle->pulse) {
                PI_BSD_DOM2_PWD_REG = handle->pulse;
            }
        }
        g_apPiDomainTimingCache[domain] = handle;
    }
    PI_DRAM_ADDR_REG = osVirtualToPhysical(dramAddress);
    PI_CART_ADDR_REG = KDM_TO_PHYS(handle->baseAddress | deviceAddress);
    switch (direction) {
    case OS_READ:
        PI_WR_LEN_REG = size - 1;
        break;
    case OS_WRITE:
        PI_RD_LEN_REG = size - 1;
        break;
    default:
        return -1;
    }
    return 0;
}
