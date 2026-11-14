#ifndef XG1_BREAKPOINT_H
#define XG1_BREAKPOINT_H

/**
 * Enter the platform debugger using break zero on MIPS or SIGTRAP on the host.
 * Execution continues after the breakpoint if the debugger or signal handler resumes it.
 */
#if defined(__mips__)
#define N64_DEBUG_BREAK() __asm__ volatile("break 0")
/** Enter the cartridge monitor's status-error breakpoint, code one. */
/** SN ASN64 places the single break operand in the low code field. */
#define N64_MONITOR_STATUS_BREAK() __asm__ volatile("break 0x400")
#else
#include <signal.h>

#define N64_DEBUG_BREAK() raise(SIGTRAP)
/** Enter the host debugger for a cartridge monitor status error. */
#define N64_MONITOR_STATUS_BREAK() raise(SIGTRAP)
#endif

#endif
