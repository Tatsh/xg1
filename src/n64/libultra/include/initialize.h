#ifndef XG1_N64_LIBULTRA_INITIALIZE_H
#define XG1_N64_LIBULTRA_INITIALIZE_H

/**
 * @file
 * Globals that osInitialize() configures (clock rates, reset type, and the NMI buffer) and the
 * SDK routines for the CPU status and floating-point control registers, the exception vector,
 * the instruction cache, and the debugger TLB mapping.
 */

#include "n64/libultra/include/io.h"

/** Nonzero after osInitialize begins configuring the retail runtime.
 * @ghidraAddress USA: 0x8015f3c8
 */
extern s32 g_nOsFinalRomInitialized;
/** CPU count-register frequency in hertz after initialisation.
 * A nonzero cartridge clock word overrides the initial value before scaling.
 * @ghidraAddress USA: 0x8009a5d8
 */
extern u64 g_qwSystemClockRate;
/** Video-interface clock frequency in hertz for the boot television system.
 * @ghidraAddress USA: 0x8009a5e0
 */
extern u32 g_dwVideoClockHz;
/** Pre-NMI shutdown latch, initially zero and set by the exception handler.
 * @ghidraAddress USA: 0x8009a5e4
 */
extern u32 g_dwOsPreNmiInterruptHandled;
/** Boot reset type; zero identifies a cold boot requiring NMI-buffer clearing.
 * @ghidraAddress USA: 0x8000030c
 */
extern u32 g_dwOsResetType;
/** Sixty-four application bytes preserved across a warm console reset.
 * @ghidraAddress USA: 0x8000031c
 */
extern u8 g_abOsAppNmiBuffer[64];

/** Read the CPU status register through the SDK entry point.
 * @return Current CP0 status word.
 * @ghidraAddress USA: 0x8007f4c0
 */
u32 __osGetSR(void);
/** Replace the CPU status register through the SDK entry point.
 * @param status New CP0 status word.
 * @ghidraAddress USA: 0x8007f4e0
 */
void __osSetSR(u32 status);
/** Replace floating-point control and status register 31.
 * @param control New FPU control and status word.
 * @return Previous FPU control and status word.
 * @pre The CPU status register enables coprocessor one.
 * @ghidraAddress USA: 0x8007f4d0
 */
u32 __osSetFpcCsr(u32 control);
/** Four-instruction jump to the common exception handler, copied into boot vectors.
 * @pre Entered only through an exception vector with the kernel scratch registers available.
 * @ghidraAddress USA: 0x8007e6a0
 */
void __osExceptionPreamble(void);
/** Invalidate instruction-cache lines intersecting an address range.
 * Ranges at least as large as the cache invalidate every indexed line.
 * @param address Start of the virtual-address range.
 * @param size Byte count; nonpositive counts perform no invalidation.
 * @pre The caller can execute cache instructions in kernel mode.
 * @ghidraAddress USA: 0x8007e390
 */
void osInvalICache(void *address, s32 size);
/** Install the remote-debugger mapping in TLB entry 31, preserving EntryHi.
 * Map the even page at 0xc0000000 to physical 0x80000000; invalidate the odd page.
 * @pre The caller can modify CP0 and the TLB in kernel mode.
 * @ghidraAddress USA: 0x8007f4f0
 */
void osMapTLBRdb(void);

#endif
