#ifndef XG1_OS_H
#define XG1_OS_H

#include "ultratypes.h"

/* shortcut: only the thread prefix is recovered, extend before allocating thread objects. */
typedef struct OSThread {
    struct OSThread *next;
    s32 priority;
} OSThread;

typedef struct OSMesgQueue OSMesgQueue;

typedef void *OSMesg;

struct OSMesgQueue {
    OSThread *mtQueue;
    OSThread *fullQueue;
    s32 validCount;
    s32 first;
    s32 msgCount;
    OSMesg *msg;
};

/** @ghidraAddress USA: 0x8009a5f8 */
extern OSThread g_adOsThreadTail;

/** @ghidraAddress USA: 0x8007e520 */
void osCreateMesgQueue(OSMesgQueue *queue, OSMesg *messages, s32 count);

#define OS_MESG_NOBLOCK 0
#define OS_MESG_BLOCK 1

#define OS_IM_NONE 1U

/** @ghidraAddress USA: 0x8007eff0 */
u32 osSetIntMask(u32 mask);

/** @ghidraAddress USA: 0x8009a5e8 */
extern u32 g_dwOsGlobalInterruptMask;

/** @ghidraAddress USA: 0x8007efb0 */
u32 __osDisableInt_8007EFB0(void);

/** @ghidraAddress USA: 0x8007efd0 */
void __osRestoreInt_8007EFD0(u32 mask);

/** @ghidraAddress USA: 0x80091580 */
void __osSetGlobalIntMask(u32 mask);

/** @ghidraAddress USA: 0x80091520 */
void __osResetGlobalIntMask(u32 mask);

/** @ghidraAddress USA: 0x8007f550 */
s32 osRecvMesg(OSMesgQueue *queue, OSMesg *message, s32 flags);

/** @ghidraAddress USA: 0x801608b0 */
extern OSMesgQueue g_siAccessQueue;

/** @ghidraAddress USA: 0x801608a8 */
extern OSMesg g_pSiAccessTokenMessage;

/** @ghidraAddress USA: 0x80162eb0 */
extern OSMesgQueue g_piAccessQueue;

/** @ghidraAddress USA: 0x80162ea8 */
extern OSMesg g_pPiAccessTokenMessage;

/** @ghidraAddress USA: 0x8007f690 */
s32 osSendMesg(OSMesgQueue *queue, OSMesg message, s32 flags);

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

/** @ghidraAddress USA: 0x8007fa80 */
void __osDequeueThread(OSThread **queue, OSThread *thread);

/** @ghidraAddress USA: 0x80089980 */
s32 osGetThreadPri(OSThread *thread);

#endif
