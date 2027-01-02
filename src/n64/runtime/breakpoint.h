#ifndef XG1_BREAKPOINT_H
#define XG1_BREAKPOINT_H

/**
 * @file
 * Debugger breakpoint macros for the N64 build and the host build.
 */

/**
 * Enter the platform debugger using break zero on MIPS or SIGTRAP on the host.
 * Execution continues after the breakpoint if the debugger or signal handler resumes it.
 */
#if defined(__mips__)
#define N64_DEBUG_BREAK() __asm__ volatile("break 0")
/** Enter the cartridge monitor's status-error breakpoint, code one. */
/** SN ASN64 places the single break operand in the low code field. */
#if defined(XG1_LIBDRAGON_BUILD)
/* GCC's assembler rejects SN's 0x400 operand; this is the same MIPS break instruction. */
#define N64_MONITOR_STATUS_BREAK() __asm__ volatile(".word 0x0001000d")
#else
#define N64_MONITOR_STATUS_BREAK() __asm__ volatile("break 0x400")
#endif
#else
#include <signal.h>

#define N64_DEBUG_BREAK() raise(SIGTRAP)
/** Enter the host debugger for a cartridge monitor status error. */
#define N64_MONITOR_STATUS_BREAK() raise(SIGTRAP)
#endif

#endif
