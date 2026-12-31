#include "n64/monitor/cartridgemonitor.h"
#include "n64/monitor/mfs.h"

/** Absolute link-time bias for monitor-private high addresses. */
extern char __cartridgeMonitorHighAddressBias[];

void TransferCartridgeMonitorMemory(s32 direction) {
    volatile u8 *window = (volatile u8 *)CARTRIDGE_MONITOR_DATA_WINDOW;
    u32 address = ReadMfsCmdReg(CARTRIDGE_MONITOR_ADDRESS_REGISTER);
    u32 remaining = ReadMfsCmdReg(CARTRIDGE_MONITOR_LENGTH_REGISTER);
    u32 regionIndex;
    u32 count;
    u32 capabilities;
    u32 previousAddress;

    if (address > CARTRIDGE_MONITOR_DIRECT_ADDRESS_LIMIT) {
        address += (u32)(unsigned long)__cartridgeMonitorHighAddressBias;
    }
    while (remaining != 0) {
        regionIndex = 0;
        while (g_asCartridgeMonitorMemoryRegions[regionIndex].endAddress < address) {
            regionIndex++;
        }
        regionIndex *= sizeof(CartridgeMonitorMemoryRegion);
        previousAddress = address - 1;
        count =
            ((const CartridgeMonitorMemoryRegion *)((const u8 *)g_asCartridgeMonitorMemoryRegions +
                                                    regionIndex))
                ->endAddress -
            previousAddress;
        if (remaining < count) {
            count = remaining;
        }
        capabilities =
            ((const CartridgeMonitorMemoryRegion *)((const u8 *)g_asCartridgeMonitorMemoryRegions +
                                                    regionIndex))
                ->capabilities;
        if ((capabilities & direction) == 0) {
            if (direction == CARTRIDGE_MONITOR_TRANSFER_TARGET_TO_HOST) {
                FillPiMappedMemoryBytes(window, 0, count);
            }
        } else if (capabilities & CARTRIDGE_MONITOR_REGION_PI_BYTES) {
            if (direction == CARTRIDGE_MONITOR_TRANSFER_TARGET_TO_HOST) {
                CopyBetweenPiMappedByteRanges(window, (volatile u8 *)(unsigned long)address, count);
            } else {
                CopyBetweenPiMappedByteRanges((volatile u8 *)(unsigned long)address, window, count);
            }
        } else if (direction == CARTRIDGE_MONITOR_TRANSFER_TARGET_TO_HOST) {
            WriteRamBufferThroughPiWords(window, (const u8 *)(unsigned long)address, count);
        } else if (capabilities & CARTRIDGE_MONITOR_REGION_WORD_STORES) {
            CopyPiMappedBytesUsingWordStores(window, (u8 *)(unsigned long)address, count);
        } else {
            CopyPiMappedBytesToRam(window, (u8 *)(unsigned long)address, count);
        }
        window += count;
        remaining -= count;
        address += count;
    }
}
