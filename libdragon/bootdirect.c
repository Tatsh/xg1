#include "n64/libultra/include/io.h"
#include "n64/runtime/bootunpack.h"

enum { BOOT_SI_BUSY_MASK = 3, BOOT_PIF_CONTROL_OFFSET = 60, BOOT_PIF_GAME_STARTED = 8 };

/** First byte of the linked program; the IPL3 enters the program here. */
extern u8 g_abProgramStart[];
/** End of the loaded part of the linked program. */
extern u8 g_abProgramEnd[];
/** Absolute linker value giving the cartridge offset of the complete program image. */
extern u8 g_abProgramRomOffset[];

/* The IPL3 copies only the start of the program from the cartridge. The complete program image
 * follows the original cartridge data and is copied over it with one PI transfer, rewriting the
 * running boot code with the same bytes. */
void UnpackBootPayloadAndExecute(void) {
    volatile u32 *pifControl = (volatile u32 *)(K1BASE | (PIF_RAM_START + BOOT_PIF_CONTROL_OFFSET));
    u32 pifValue;

    while (SI_STATUS_REG & BOOT_SI_BUSY_MASK) {
    }
    pifValue = *pifControl;
    while (SI_STATUS_REG & BOOT_SI_BUSY_MASK) {
    }
    *pifControl = pifValue | BOOT_PIF_GAME_STARTED;

    osWritebackDCacheAll_8004B464();
    while (PI_STATUS_REG & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
    }
    PI_DRAM_ADDR_REG = (u32)g_abProgramStart - K0BASE;
    PI_CART_ADDR_REG = PI_DOM1_ADDR2 + (u32)g_abProgramRomOffset;
    PI_WR_LEN_REG = (u32)(g_abProgramEnd - g_abProgramStart) - 1;
    while (PI_STATUS_REG & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
    }
    osWritebackDCacheAll_8004B464();
    StartGameRuntime();
}
