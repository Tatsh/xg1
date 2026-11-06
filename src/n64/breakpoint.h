#ifndef XG1_BREAKPOINT_H
#define XG1_BREAKPOINT_H

#if defined(__mips__)
#define N64_DEBUG_BREAK() __asm__ volatile("break 0")
#else
#include <signal.h>

#define N64_DEBUG_BREAK() raise(SIGTRAP)
#endif

#endif
