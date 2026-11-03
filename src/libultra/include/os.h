#ifndef XG1_OS_H
#define XG1_OS_H

#include "ultratypes.h"

/* shortcut: only the thread prefix is recovered, extend before allocating thread objects. */
typedef struct OSThread {
    struct OSThread *next;
    s32 priority;
} OSThread;

/** @ghidraAddress USA: 0x8009a608 */
extern OSThread *g_pOsRunningThread;

/** @ghidraAddress USA: 0x80089980 */
s32 osGetThreadPri(OSThread *thread);

#endif
