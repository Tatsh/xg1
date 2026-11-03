#ifndef XG1_OS_H
#define XG1_OS_H

#include "ultratypes.h"

/* shortcut: only the thread prefix is recovered, extend before allocating thread objects. */
typedef struct OSThread {
    struct OSThread *next;
    s32 priority;
} OSThread;

typedef struct OSMesgQueue OSMesgQueue;

typedef struct {
    s32 active;
    OSThread *thread;
    OSMesgQueue *commandQueue;
    u8 unknown[16]; /* +0x0C: full descriptor size is 28 bytes. */
} OSDeviceManager;

/** @ghidraAddress USA: 0x8009b7d8 */
extern OSDeviceManager g_piDeviceManager;

/** @ghidraAddress USA: 0x800919e0 */
OSMesgQueue *osPiGetCmdQueue(void);

/** @ghidraAddress USA: 0x8009a608 */
extern OSThread *g_pOsRunningThread;

/** @ghidraAddress USA: 0x80089980 */
s32 osGetThreadPri(OSThread *thread);

#endif
