#ifndef XG1_N64_LIBULTRA_EPIRAWDMA_H
#define XG1_N64_LIBULTRA_EPIRAWDMA_H

/**
 * @file
 * PI domain-one timing registers, the last device handle selected for each PI domain, and the
 * SDK routine that starts a raw DMA through a PI handle.
 */

#include "io.h"

/** Uncached PI domain-one latency register. */
#define PI_BSD_DOM1_LAT_REG (*(volatile u32 *)0xA4600014)
/** Uncached PI domain-one pulse-width register. */
#define PI_BSD_DOM1_PWD_REG (*(volatile u32 *)0xA4600018)
/** Uncached PI domain-one page-size register. */
#define PI_BSD_DOM1_PGS_REG (*(volatile u32 *)0xA460001C)
/** Uncached PI domain-one release-duration register. */
#define PI_BSD_DOM1_RLS_REG (*(volatile u32 *)0xA4600020)

/**
 * Last selected device handle for each PI timing domain, indexed by PI_DOMAIN1 or PI_DOMAIN2.
 * Each entry must point to a valid handle before handle-based DMA begins.
 * @ghidraAddress USA: 0x8009b7f8
 */
extern OSPiHandle *g_apPiDomainTimingCache[2];

/**
 * Poll PI until idle, select device timing when the handle changes, and start a DMA transfer.
 * Timing registers are written only for parameters differing from the previous domain handle.
 * Handle selection and DMA address writes also occur for an unsupported direction.
 * This routine does not acquire PI access, maintain caches, or wait for DMA completion.
 * @param handle Valid device handle with domain PI_DOMAIN1 or PI_DOMAIN2.
 * @param direction OS_READ transfers device to DRAM; OS_WRITE transfers DRAM to device.
 * @param deviceAddress Device offset combined with handle->baseAddress by bitwise OR.
 * @param dramAddress DMA buffer address translated by osVirtualToPhysical.
 * @param size Transfer length in bytes; hardware receives size minus one without validation.
 * @return Zero after starting DMA; minus one for an unsupported direction. Polling has no timeout.
 * @pre DMA addresses, length, cache state, and PI ownership satisfy hardware requirements.
 * @ghidraAddress USA: 0x800903f0
 */
s32 osEPiRawStartDma(
    OSPiHandle *handle, s32 direction, u32 deviceAddress, void *dramAddress, u32 size);

#endif
