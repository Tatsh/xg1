#ifndef XG1_BREAKPOINT_H
#define XG1_BREAKPOINT_H

/**
 * Enter the platform debugger using break zero on MIPS or SIGTRAP on the host.
 * Execution continues after the breakpoint if the debugger or signal handler resumes it.
 */
#if defined(__mips__)
#define N64_DEBUG_BREAK() __asm__ volatile("break 0")
#else
#include <signal.h>

#define N64_DEBUG_BREAK() raise(SIGTRAP)
#endif

#endif
